# This file has true randomness for the board, and will generate a new board with two distinct words
# If the program has not found a distinct pair, it will run the board from main.asm

# One entry point for both console and bitmap/MMIO play.
# The board is generated randomly at startup by generate_pair (no fixed board).
# MARS default memory,
# pseudo-instructions enabled and delayed branching disabled.
.text
.globl main
main:
    la $a0, welcome
    jal puts
    la $a0, dictFile
    la $a1, dictBuffer
    li $a2, 1500000
    jal load_dictionary
    blez $v0, dictionaryError
    li $t0,1500000
    beq $v0,$t0,dictionaryError
    sw $v0, dictSize
    la $t0, dictBuffer
    addu $t0,$t0,$v0
    sb $zero,0($t0)
    la $a0,dictBuffer
    la $a1,indexTable
    jal build_letter_index
    li $v0,30
    syscall
    move $a1,$a0
    li $a0,0
    li $v0,40
    syscall
    # The connected MARS keyboard tool sets transmitter-ready at attach time.
    lui $t0,0xffff
    lw $t1,8($t0)
    andi $t1,$t1,1
    beqz $t1,newRound
    sw $t1,keyMode
    b newRound

newRound:
    la $a0,dictBuffer
    la $a1,indexTable
    lw $a2,dictSize
    la $a3,boardLetters
    jal generate_pair
    sw $v0,witness
    sw $v1,witness+4
restartRound:
    la $t0,titleText
    sw $t0,screenTitle
    li $t0,44
resetHistory:
    sw $zero,edgeMasks($t0)
    addiu $t0,$t0,-4
    bgez $t0,resetHistory
    sw $zero,statusText
    sw $zero,usedLetters
    sw $zero,wordCount
	sw $zero,historyCount
    sw $zero,connector
    sw $zero,finished
    sw $zero,acceptedLength
    sb $zero,acceptedWord
    jal clearDraft
    la $a0,roundText
    jal puts
    jal showBoard
    jal redraw
readTurn:
    move $s3,$zero
    lw $t0,keyMode
    bnez $t0,readKeys
    la $a0,prompt
    jal puts
    la $a0,currentWord
    jal puts
    lw $t0,liveConsole
    beqz $t0,readConsoleLine
    # A one-character syscall 8 read returns immediately in the Run I/O pane.
    # Leave slash commands line-buffered so their names can still be edited.
    la $a0,line
    li $a1,2
    li $v0,8
    syscall
    lbu $t0,line
    bne $t0,47,consoleInputReady
    la $a0,line
    addiu $a0,$a0,1
    li $a1,127
    b readConsoleBuffer
readConsoleLine:
    la $a0,line
    li $a1,128
readConsoleBuffer:
    li $v0,8
    syscall
consoleInputReady:
    la $a0,line
    jal normalize
    jal newline
    la $t0,line
    lb $t1,0($t0)
    beq $t1,47,slashCommand
    lw $t2,liveConsole
    beqz $t2,consoleCheckFinished
    beq $t1,48,restartRound       # 0 is available even if R is on the board.
consoleCheckFinished:
    # All two-key commands have length two, below the minimum word length.
    lw $t2,finished
    beqz $t2,activeInput
    la $a0,line
    la $a1,restartCode
    jal sameString
    bnez $v0,restartRound
    b afterWin
activeInput:
    sw $zero,statusText
    beq $t1,49,eraseWord
    beq $t1,45,deleteOne
    la $a0,line
    jal word_length
    beqz $v0,submitDraft
    la $s3,line
    bne $v0,2,consoleLetter
    lbu $t0,0($s3)
    lbu $t1,1($s3)
    bne $t0,$t1,consoleLetter
    beq $t0,82,restartRound
    beq $t0,88,deleteOne
    beq $t0,69,submitDraft
consoleLetter:
    lbu $t0,0($s3)
    beqz $t0,readTurn
    addiu $s3,$s3,1
    b findDraftLetter
readKeys:
    la $a0,prompt
    jal puts
    la $a0,currentWord
    jal puts
    jal newline
    jal nextSelection
    sw $zero,statusText
    beq $v0,27,leaveKeys
    beq $v0,10,submitDraft
    beq $v0,13,submitDraft
    beq $v0,49,eraseWord
    beq $v0,8,deleteOne
    beq $v0,127,deleteOne
    move $t0,$v0
    b findDraftLetter
findDraftLetter:
    li $t3,0
findDraftIndex:
    lbu $t1,boardLetters($t3)
    beq $t0,$t1,appendIndex
    addiu $t3,$t3,1
    blt $t3,12,findDraftIndex
    b offBoard
appendIndex:
    lw $t4,currentLength
    bge $t4,15,tooMany
    beqz $t4,appendValid
    addiu $t5,$t4,-1
    sll $t5,$t5,2
    lw $t6,currentPath($t5)
    li $t7,3
    divu $t6,$t7
    mflo $t8
    divu $t3,$t7
    mflo $t9
    beq $t8,$t9,sameSide
appendValid:
    sll $t5,$t4,2
    sw $t3,currentPath($t5)
    lbu $t6,boardLetters($t3)
    sb $t6,currentWord($t4)
    addiu $t4,$t4,1
    sb $zero,currentWord($t4)
    sw $t4,currentLength
    li $a0,76
    jal soundCue
    b echoDraft
# The connector, if present, is always the first character and path index.
eraseWord:
    move $s3,$zero
    lw $t0,connector
    sne $t0,$t0,$zero
    sw $t0,currentLength
    sb $zero,currentWord($t0)
    b deleteCue
deleteOne:
    move $s3,$zero
    lw $t0,currentLength
    lw $t1,connector
    beqz $t1,canDelete
    beq $t0,1,undoPrevious
canDelete:
    beqz $t0,echoDraft
    addiu $t0,$t0,-1
    sw $t0,currentLength
    sb $zero,currentWord($t0)
deleteCue:
    li $a0,60
    jal soundCue
echoDraft:
    la $a0,draftText
    jal puts
    la $a0,currentWord
    jal puts
    jal newline
    jal redraw
    bnez $s3,consoleLetter
    b readTurn
submitDraft:
    la $a0,currentWord
submit:
    move $s0,$a0
    jal checkLength
    beq $v0,1,tooFew
    beq $v0,2,tooMany
    move $a0,$s0
    la $a1,boardLetters
    jal checkBoardLetters
    bnez $v0,offBoard
    move $a0,$s0
    la $a1,boardLetters
    jal checkSides
    bnez $v0,sameSide
    move $a0,$s0
    lw $a1,connector
    jal checkConnection
    bnez $v0,badChain
    move $a0,$s0
    la $a1,indexTable
    jal find_dictionary_word
    beqz $v0,unknownWord
    # Commit only after every validation check passes.
    move $a0,$s0
    la $a1,boardLetters
    jal updateUsedLetters
    jal updateWordCount
    move $a0,$s0
    jal rememberWord
    move $a0, $s0
    jal saveHistory
    jal clearDraft
    la $a0,acceptedText
    jal puts
    la $a0,acceptedWord
    jal puts
    jal newline
    jal showBoard
    jal redraw
    lw $t0,visual
    beqz $t0,checkAfterFlight
    jal harborFlight
checkAfterFlight:
    jal checkWin
    bnez $v0,wonRound
    lw $t0,budget
    beqz $t0,acceptedCue
    lw $t1,wordCount
    blt $t1,$t0,acceptedCue
    li $t0,2
    sw $t0,finished
    sw $zero,keyMode
    la $t0,lossTitle
    sw $t0,screenTitle
    jal redraw
    la $a0,lossText
    jal puts
    li $a0,40
    jal soundCue
    b afterWin
undoPrevious:
	jal undoWord
	b deleteCue
acceptedCue:
    lw $t0,connector
    sb $t0,currentWord
    la $t1,currentWord
    sb $zero,1($t1)
    lw $t0,acceptedLength
    addiu $t0,$t0,-1
    sll $t0,$t0,2
    lw $t1,acceptedPath($t0)
    sw $t1,currentPath
    li $t0,1
    sw $t0,currentLength
    jal redraw
    li $a0,67
    jal soundCue
    b readTurn
tooFew:
    la $a0,shortText
    b reject
tooMany:
    la $a0,longText
    b reject
offBoard:
    la $a0,boardError
    b reject
sameSide:
    la $a0,sideError
    b reject
badChain:
    lw $t0,connector
    la $t1,chainLetter
    sb $t0,0($t1)
    la $a0,chainError
    b reject
unknownWord:
    la $a0,wordError
reject:
    move $s1,$a0
    jal puts
    jal newline
    li $a0,43
    jal soundCue
    sw $s1,statusText
    jal redraw
    lw $t0,keyMode
    bnez $t0,readTurn
    lw $t0,liveConsole
    beqz $t0,readTurn
    la $a0,recoveryHelp
    jal puts
    b readTurn
wonRound:
    la $t0,winTitle
    sw $t0,screenTitle
    jal redraw
    li $t0,1
    sw $t0,finished
    sw $zero,keyMode
    la $a0,winText
    jal puts
    lw $a0,wordCount
    jal number
    la $a0,winTail
    jal puts
    lw $t0,wordCount
    lw $t1,best
    beqz $t1,saveBest
    bge $t0,$t1,showBest
saveBest:
    sw $t0,best
showBest:
    lw $a0,best
    jal number
    jal newline
    li $a0,84
    jal soundCue
    lw $t0,visual
    beqz $t0,afterWin
    lw $a0,wordCount
    jal drawStar
afterWin:
    la $a0,replayText
    jal puts
    b readTurn
dictionaryError:
    la $a0,dictError
    jal puts
quit:
    li $v0,10
    syscall

.include "renderer.inc"
.include "gamelogic.asm"
.include "dictionary.asm"
.include "input.asm"
