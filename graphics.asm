# Standalone renderer demonstration. Run main.asm to play.
.text
.text
.globl main
main:
    jal loadDemo
    jal renderGame
    nop
demoLoop:
    la $a0,consoleHelp
    li $v0,4
    syscall
    la $a0,inputBuffer
    li $a1,32
    li $v0,8
    syscall
    lbu $t0,inputBuffer
    beq $t0,81,demoQuit
    nop
    beq $t0,113,demoQuit
    nop
    beq $t0,70,demoFail
    nop
    beq $t0,102,demoFail
    nop
    beq $t0,83,demoStar
    nop
    beq $t0,115,demoStar
    nop
    jal renderGame
    nop
    b demoLoop
    nop
demoFail:
    la $a0,failureWord
    la $a1,failureMessage
    jal drawFailureBox
    nop
    # Integration: Eadan owns sleep and redraw, not drawFailureBox.
    li $a0,3000
    li $v0,32
    syscall
    jal renderGame
    nop
    b demoLoop
    nop
demoStar:
    li $a0,2
    jal drawStar
    nop
    b demoLoop
    nop
demoQuit:
    li $v0,10
    syscall


loadDemo:
    la $t0,sampleBoard
    la $t1,boardLetters
    li $t2,13
    # Copy the board, then initialize both sample paths used in the old demo.
    la $t4,demoSegments
demoSegment:
    lbu $t3,0($t0)
    sb $t3,0($t1)
    addiu $t0,$t0,1
    addiu $t1,$t1,1
    addiu $t2,$t2,-1
    bnez $t2,demoSegment
    lw $t0,0($t4)
    beqz $t0,demoReady
    lw $t1,4($t4)
    lw $t2,8($t4)
    addiu $t4,$t4,12
    b demoSegment
demoReady:
    li $t0,7
    sw $t0,acceptedLength
    li $t0,4
    sw $t0,currentLength
    jr $ra
.include "renderer.inc"
.data
usedLetters: .word 0x9d9
sampleBoard: .asciiz "ABCDEFGHIJKL"
consoleHelp: .asciiz "Graphics demo: F failure, S star, R redraw, Q quit.\n"
inputBuffer: .space 32
failureWord: .asciiz "CAT"
failureMessage: .asciiz "IS NOT VALID"
sampleDraft: .asciiz "GKCF"
sampleLast: .asciiz "AEIDHLG"
.align 2
sampleDraftPath: .word 6,10,2,5
sampleLastPath: .word 0,4,8,3,7,11,6
demoSegments: .word sampleDraft,currentWord,5,sampleLast,acceptedWord,8
              .word sampleDraftPath,currentPath,16,sampleLastPath,acceptedPath,28,0
