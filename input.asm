# Command dispatch, device I/O and state presentation for main.asm.
.data
.align 2
dictBuffer: .space 1500001
.align 2
indexTable: .space 104
dictSize: .word 0
connector: .word 0
finished: .word 0
visual: .word 1
audioOn: .word 1
best: .word 0
budget: .word 0
witness: .space 8
line: .space 128
sideKeys: .asciiz "WASD"
dictFile: .asciiz "validwords.txt"
openingFirst: .asciiz "SNOWFLAKE"
openingSecond: .asciiz "ECLIPSE"
welcome: .asciiz "LETTER BOXED | Twelve-letter relay\nCover all 12 letters. Aim for two linked words.\n"
roundText: .asciiz "\nNew attempt. Follow the controls on the board. /HELP lists Run I/O commands.\n"
prompt: .asciiz "> "
recoveryHelp: .asciiz "Draft kept. Press - to delete one letter, 1 to clear the draft, Enter to submit, or 0 to restart this board.\n"
rules: .asciiz "Graphical Run I/O: type letters, Enter submits, minus deletes one letter, 1 clears the draft. Press 0 to restart, or type /RR then Enter. Terminal: Return delivers a line, EE or blank submits, XX deletes, RR retries.\nAccepted paths are red. Purple is the draft. The last letter starts the next word automatically.\n/KEYS switches to live letters, Enter submits, Backspace deletes one letter, 1 clears the draft, Esc exits keyboard mode.\n/VIEW /SOUND /BOARD /HINT /NEXT /RELAY /FREE /QUIT\n"
dictError: .asciiz "Dictionary unavailable or too large. Launch MARS from the folder containing validwords.txt.\n"
boardHeading: .asciiz "Top / Left / Bottom / Right: "
separator: .asciiz " | "
scoreText: .asciiz "Words: "
missingText: .asciiz " | Unused: "
nextText: .asciiz " | Start: "
relayText: .asciiz " | Limit: 3"
draftText: .asciiz "Draft: "
acceptedText: .asciiz "Accepted: "
shortText: .asciiz "MINIMUM 3 LETTERS"
longText: .asciiz "MAXIMUM 15 LETTERS"
boardError: .asciiz "LETTER OFF BOARD"
sideError: .asciiz "SWITCH SIDES"
chainError: .ascii "START WITH "
chainLetter: .asciiz "E"
wordError: .asciiz "WORD NOT IN LIST"
errorTitle: .asciiz "TRY AGAIN"
winText: .asciiz "Board cleared in "
winTail: .asciiz " word(s). Session best: "
replayText: .asciiz "Round over. /RR retries this board. /NEXT starts another. /QUIT exits.\n"
hintText: .asciiz "Two-word route: starts with "
hintLength: .asciiz ", length "
hintEnd: .asciiz ".\n"
hintRestart: .asciiz "This clue starts from a fresh board. RR retries.\n"
keyText: .asciiz "MMIO: type letters, Enter submits, Backspace deletes one letter, 1 clears the draft, Esc returns to Run I/O.\n"
consoleText: .asciiz "Run I/O controls active.\n"
optionOn: .asciiz "ON\n"
optionOff: .asciiz "OFF\n"
badCommand: .asciiz "Unknown command. Type /HELP.\n"
winTitle: .asciiz "BOARD CLEARED"
lossTitle: .asciiz "RELAY ENDED"
lossText: .asciiz "Relay over: three words used with letters remaining.\n"
restartCode: .asciiz "RR"
helpCode: .asciiz "/HELP"
boardCode: .asciiz "/BOARD"
hintCode: .asciiz "/HINT"
nextCode: .asciiz "/NEXT"
relayCode: .asciiz "/RELAY"
freeCode: .asciiz "/FREE"
viewCode: .asciiz "/VIEW"
soundCode: .asciiz "/SOUND"
guiRestart: .asciiz "/RR"
guiDelete: .asciiz "/XX"
guiEnter: .asciiz "/EE"
keysCode: .asciiz "/KEYS"
quitCode: .asciiz "/QUIT"
.align 2
commands: .word helpCode,helpCommand,boardCode,boardCommand,hintCode,hintCommand,nextCode,newRound
          .word relayCode,relayCommand,freeCode,freeCommand,viewCode,viewCommand,soundCode,soundCommand
          .word keysCode,keysCommand,quitCode,quit,guiRestart,restartRound,guiDelete,deleteCommand,guiEnter,enterCommand,0,0
.text
slashCommand:
    # Optional positional selection: /WJ is top first. Prefixing the pair
    # leaves AL and other two-letter drafts available for literal typing.
    la $t3,line
    lbu $t0,1($t3)
    lbu $t1,2($t3)
    beqz $t1,commandLookup
    lbu $t2,3($t3)
    bnez $t2,commandLookup
    lw $t2,finished
    bnez $t2,commandLookup
selectSide:
    la $t2,sideKeys
    li $t3,0
sideScan:
    lbu $t4,0($t2)
    beqz $t4,commandLookup
    beq $t4,$t0,sideFoundInput
    addiu $t2,$t2,1
    addiu $t3,$t3,3
    b sideScan
sideFoundInput:
    addiu $t1,$t1,-74
    bltz $t1,commandLookup
    bgt $t1,2,commandLookup
    addu $t3,$t3,$t1
    sw $zero,statusText
    b appendIndex
commandLookup:
    la $s2,commands
commandScan:
    lw $a1,0($s2)
    beqz $a1,unknownCommand
    la $a0,line
    jal sameString
    bnez $v0,dispatch
    addiu $s2,$s2,8
    b commandScan
dispatch:
    lw $t0,4($s2)
    jr $t0
deleteCommand:
    lw $t0,finished
    bnez $t0,afterWin
    sw $zero,statusText
    b deleteOne
enterCommand:
    lw $t0,finished
    bnez $t0,afterWin
    sw $zero,statusText
    b submitDraft
unknownCommand:
    la $a0,badCommand
    jal puts
    b readTurn
helpCommand:
    la $a0,rules
    jal puts
    b readTurn
boardCommand:
    jal showBoard
    b readTurn
hintCommand:
    lw $t0,finished
    bnez $t0,afterWin
    lw $s2,witness
    lw $t0,wordCount
    beqz $t0,printClue
    # A matching connector alone does not prove the second word will cover
    # every missing letter. Only promise the stored route after its first word.
    la $t0,acceptedWord
    move $t1,$s2
matchWitness:
    lbu $t2,0($t0)
    lbu $t3,0($t1)
    beqz $t2,checkWitnessEnd
    bne $t2,$t3,clueFromStart
    addiu $t0,$t0,1
    addiu $t1,$t1,1
    b matchWitness
checkWitnessEnd:
    beqz $t3,secondClue
    beq $t3,10,secondClue
    bne $t3,13,clueFromStart
secondClue:
    lw $s2,witness+4
    b printClue
clueFromStart:
    la $a0,hintRestart
    jal puts
    lw $s2,witness
printClue:
    la $a0,hintText
    jal puts
    lbu $a0,0($s2)
    jal character
    la $a0,hintLength
    jal puts
    move $a0,$s2
    jal word_length
    move $a0,$v0
    jal number
    la $a0,hintEnd
    jal puts
    b readTurn
relayCommand:
    li $t0,3
    sw $t0,budget
    b restartRound
freeCommand:
    sw $zero,budget
    b restartRound
viewCommand:
    lw $t0,visual
    xori $a0,$t0,1
    sw $a0,visual
    sw $a0,forcePresent
    jal printToggle
    jal redraw
    lw $t0,finished
    bne $t0,1,readTurn
    lw $t0,visual
    beqz $t0,readTurn
    lw $a0,wordCount
    jal drawStar
    b readTurn
soundCommand:
    lw $t0,audioOn
    xori $a0,$t0,1
    sw $a0,audioOn
    jal printToggle
    li $a0,72
    jal soundCue
    b readTurn
keysCommand:
    sw $zero,keyHead
    sw $zero,keyTail
    lw $t0,finished
    bnez $t0,afterWin
    li $t0,1
    sw $t0,keyMode
    jal redraw
    la $a0,keyText
    jal puts
    b readTurn
leaveKeys:
    sw $zero,keyMode
    jal redraw
    la $a0,consoleText
    jal puts
    b readTurn
# Receiver control bit zero signals a ready byte. Reading data acknowledges it.
nextSelection:
    lw $t2,keyHead
    lw $t3,keyTail
    beq $t2,$t3,keyHardware
    lbu $v0,keyQueue($t2)
    addiu $t2,$t2,1
    andi $t2,$t2,63
    sw $t2,keyHead
    b decodeKey
keyHardware:
    lui $t0,0xffff
keyWait:
    lw $t1,0($t0)
    andi $t1,$t1,1
    beqz $t1,keyWait
    lbu $v0,4($t0)
decodeKey:
    blt $v0,97,keyReady
    bgt $v0,122,keyReady
    addiu $v0,$v0,-32
keyReady:
    jr $ra
# Mark a valid word's last letter and reconstruct its path for the renderer.
rememberWord:
    li $t0,0
rememberLoop:
    lbu $t1,0($a0)
    beqz $t1,rememberEnd
    sb $t1,acceptedWord($t0)
    li $t2,0
rememberIndex:
    lbu $t3,boardLetters($t2)
    beq $t3,$t1,rememberFound
    addiu $t2,$t2,1
    b rememberIndex
rememberFound:
    sll $t3,$t0,2
    sw $t2,acceptedPath($t3)
    beqz $t0,rememberConnector
    addiu $t4,$t3,-4
    lw $t4,acceptedPath($t4)
    sll $t4,$t4,2
    lw $t5,edgeMasks($t4)
    li $t6,1
    sllv $t6,$t6,$t2
    or $t5,$t5,$t6
    sw $t5,edgeMasks($t4)
rememberConnector:
    sw $t1,connector
    addiu $t0,$t0,1
    addiu $a0,$a0,1
    b rememberLoop
rememberEnd:
    sb $zero,acceptedWord($t0)
    sw $t0,acceptedLength
    jr $ra
clearDraft:
    sw $zero,currentLength
    sb $zero,currentWord
    jr $ra
normalize:
    lbu $t0,0($a0)
    beqz $t0,normalized
    beq $t0,10,normalized
    beq $t0,13,normalized
    blt $t0,97,normalizeNext
    bgt $t0,122,normalizeNext
    addiu $t0,$t0,-32
    sb $t0,0($a0)
normalizeNext:
    addiu $a0,$a0,1
    b normalize
normalized:
    sb $zero,0($a0)
    jr $ra
sameString:
    lbu $t0,0($a0)
    lbu $t1,0($a1)
    bne $t0,$t1,different
    beqz $t0,identical
    addiu $a0,$a0,1
    addiu $a1,$a1,1
    b sameString
different:
    li $v0,0
    jr $ra
identical:
    li $v0,1
    jr $ra
showBoard:
    addiu $sp,$sp,-4
    sw $ra,0($sp)
    la $a0,boardHeading
    jal puts
    li $t0,0
    li $t1,0
printSide:
    lbu $a0,boardLetters($t0)
    jal character
    addiu $t0,$t0,1
    addiu $t1,$t1,1
    beq $t0,12,printScore
    bne $t1,3,printSide
    la $a0,separator
    jal puts
    li $t1,0
    b printSide
printScore:
    jal newline
    la $a0,scoreText
    jal puts
    lw $a0,wordCount
    jal number
    la $a0,missingText
    jal puts
    li $t0,0
    lw $t1,usedLetters
unusedLoop:
    andi $t2,$t1,1
    bnez $t2,unusedNext
    lbu $a0,boardLetters($t0)
    jal character
unusedNext:
    srl $t1,$t1,1
    addiu $t0,$t0,1
    blt $t0,12,unusedLoop
    la $a0,nextText
    jal puts
    lw $a0,connector
    bnez $a0,printConnector
    li $a0,45
printConnector:
    jal character
    lw $t0,budget
    beqz $t0,statusDone
    la $a0,relayText
    jal puts
statusDone:
    jal newline
    lw $ra,0($sp)
    addiu $sp,$sp,4
    jr $ra
redraw:
    lw $t0,visual
    bnez $t0,renderGame
    jr $ra
printToggle:
    beqz $a0,toggleOff
    la $a0,optionOn
    b puts
toggleOff:
    la $a0,optionOff
    b puts
soundCue:
    lw $t0,audioOn
    beqz $t0,soundDone
    # Single-note controls return immediately. Scoring events use a short
    # melodic contour. Only the gap uses sleep; MIDI playback is asynchronous.
    move $t1,$a0
    li $t2,0
    beq $t1,84,victoryCue
    beq $t1,67,acceptCue
    beq $t1,40,lossCue
    b cueSingle
victoryCue:
    la $t2,winNotes
    b cueRead
acceptCue:
    la $t2,goodNotes
    b cueRead
lossCue:
    la $t2,lossNotes
cueRead:
    lbu $t1,0($t2)
    beqz $t1,soundDone
    addiu $t2,$t2,1
cueSingle:
    move $a0,$t1
    li $a1,110
    li $a2,10
    li $a3,70
    li $v0,31
    syscall
    beqz $t2,soundDone
    li $v0,32
    li $a0,75
    syscall
    b cueRead
soundDone:
    jr $ra
newline:
    li $a0,10
character:
    li $v0,11
    syscall
    jr $ra
number:
    li $v0,1
    syscall
    jr $ra
puts:
    li $v0,4
    syscall
    jr $ra

.data
winNotes: .byte 72,76,79,84,0
goodNotes: .byte 67,74,0
lossNotes: .byte 55,51,43,0
.text
