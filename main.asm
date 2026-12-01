# One entry point for both console and bitmap/MMIO play. MARS default memory,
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
    la $a0,openingFirst
    la $a1,openingSecond
    la $a2,boardLetters
    jal assign_sides
    la $t0,openingFirst
    sw $t0,witness
    la $t0,openingSecond
    sw $t0,witness+4
    b restartRound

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
    sw $zero,usedLetters
    sw $zero,wordCount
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
    lw $t0,keyMode
    bnez $t0,readKeys
    la $a0,prompt
    jal puts
    la $a0,line
    li $a1,128
    li $v0,8
    syscall
    la $a0,line
    jal normalize
    la $t0,line
    lb $t1,0($t0)
    beq $t1,47,slashCommand
    # All two-key commands have length two, below the minimum word length.
    lw $t2,finished
    beqz $t2,activeInput
    la $a0,line
    la $a1,restartCode
    jal sameString
    bnez $v0,restartRound
    b afterWin
activeInput:
    la $a0,line
    jal word_length
    beq $v0,2,pairInput
    la $a0,line
    b submit
readKeys:
    jal nextSelection
    beq $v0,81,leaveKeys
    sb $v0,line
    jal nextSelection
    beq $v0,81,leaveKeys
    la $t2,line
    sb $v0,1($t2)
    sb $zero,2($t2)
pairInput:
    lbu $t0,line
    la $t2,line
    lbu $t1,1($t2)
    bne $t0,$t1,selectSide
    beq $t0,82,restartRound
    beq $t0,88,deleteOne
    beq $t0,69,submitDraft
selectSide:
    la $t2,sideKeys
    li $t3,0
sideScan:
    lbu $t4,0($t2)
    beqz $t4,badPair
    beq $t4,$t0,sideFoundInput
    addiu $t2,$t2,1
    addiu $t3,$t3,3
    b sideScan
sideFoundInput:
    addiu $t1,$t1,-74
    bltz $t1,badPair
    bgt $t1,2,badPair
    addu $t3,$t3,$t1
    lw $t4,currentLength
    bge $t4,15,tooMany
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
deleteOne:
    lw $t0,currentLength
    beqz $t0,echoDraft
    addiu $t0,$t0,-1
    sw $t0,currentLength
    sb $zero,currentWord($t0)
    li $a0,60
    jal soundCue
echoDraft:
    la $a0,draftText
    jal puts
    la $a0,currentWord
    jal puts
    jal newline
    jal redraw
    b readTurn
badPair:
    # Typed two-letter words get the same length check as single letters.
    la $a0,line
    b submit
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
acceptedCue:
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
    lw $t0,visual
    beqz $t0,readTurn
    la $a0,errorTitle
    move $a1,$s1
    jal drawFailureBox
    li $a0,3000
    li $v0,32
    syscall
    jal redraw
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
