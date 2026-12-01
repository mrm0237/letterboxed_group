# Cloud Harbor scenery. Sprites are palette indices with zero transparency.
.include "sky-art.inc"
.data
.align 2
skyObjects:
    .word sky_cloud,12,83,3, sky_cloud,406,94,3
    .word sky_cloud,43,292,2, sky_cloud,448,268,2
    .word sky_island,48,369,3, sky_island,420,369,3
    .word sky_beacon,56,333,3, sky_beacon,430,332,3
    .word sky_spark,26,137,2, sky_spark,463,181,2
    .word sky_ship,28,201,3, 0
skyLabel: .asciiz "CLOUD HARBOR"
.text
# a0=sprite (w,h,index bytes), a1=x, a2=y, a3=integer scale.
# All calls use interior coordinates. The stride is 512 words (2048 bytes).
skySprite:
    lbu $t0,0($a0)
    lbu $t1,1($a0)
    addiu $a0,$a0,2
    sll $a2,$a2,9
    addu $a2,$a2,$a1
    sll $a2,$a2,2
    la $t2,backBuffer
    addu $t2,$t2,$a2
    sll $t8,$a3,2
    sll $t9,$a3,11
skyRow:
    move $t3,$t2
    move $t4,$t0
skyCol:
    lbu $t5,0($a0)
    addiu $a0,$a0,1
    beqz $t5,skyNext
    nop
    sll $t5,$t5,2
    lw $t5,skyColors($t5)
    move $t6,$a3
    move $t7,$t3
skyCellRow:
    move $v0,$t7
    move $v1,$a3
skyCellCol:
    sw $t5,0($v0)
    addiu $v0,$v0,4
    addiu $v1,$v1,-1
    bnez $v1,skyCellCol
    nop
    addiu $t7,$t7,2048
    addiu $t6,$t6,-1
    bnez $t6,skyCellRow
    nop
skyNext:
    addu $t3,$t3,$t8
    addiu $t4,$t4,-1
    bnez $t4,skyCol
    nop
    addu $t2,$t2,$t9
    addiu $t1,$t1,-1
    bnez $t1,skyRow
    nop
    jr $ra
    nop
drawHarbor:
    addiu $sp,$sp,-12
    sw $ra,0($sp)
    sw $s0,4($sp)
    sw $s1,8($sp)
    la $s0,skyObjects
harborObject:
    lw $a0,0($s0)
    beqz $a0,harborLabel
    nop
    lw $a1,4($s0)
    lw $a2,8($s0)
    lw $a3,12($s0)
    jal skySprite
    nop
    addiu $s0,$s0,16
    b harborObject
    nop
harborLabel:
    lw $s1,fontScale
    li $t0,1
    sw $t0,fontScale
    la $a0,skyLabel
    li $a1,18
    li $a2,23
    li $a3,BLUE
    jal drawString
    nop
    sw $s1,fontScale
    lw $ra,0($sp)
    lw $s0,4($sp)
    lw $s1,8($sp)
    addiu $sp,$sp,12
    jr $ra
    nop

# A successful delivery sends the airship up and back. Copy only its local
# rectangle to the display. Keyboard polling resumes after the short flight.
harborFlight:
    addiu $sp,$sp,-12
    sw $ra,0($sp)
    sw $s0,4($sp)
    sw $s1,8($sp)
    la $s0,flightOffsets
flightFrame:
    lb $s1,0($s0)
    bltz $s1,flightDone
    nop
    li $t0,AZURE
    sw $t0,drawColor
    li $a0,26
    li $a1,185
    li $a2,78
    li $a3,62
    jal fillRect
    nop
    la $a0,sky_ship
    addiu $a1,$s1,28
    li $a2,201
    subu $a2,$a2,$s1
    li $a3,3
    jal skySprite
    nop
    la $t0,backBuffer
    la $t1,imageBuffer
    li $t2,378984             # (185*512 + 26) * 4
    addu $t0,$t0,$t2
    addu $t1,$t1,$t2
    li $t2,62
flightBlitRow:
    li $t3,78
flightBlitCol:
    lw $t4,0($t0)
    lw $t5,0($t1)
    beq $t4,$t5,flightSkip
    nop
    sw $t4,0($t1)
flightSkip:
    addiu $t0,$t0,4
    addiu $t1,$t1,4
    addiu $t3,$t3,-1
    bnez $t3,flightBlitCol
    nop
    addiu $t0,$t0,1736
    addiu $t1,$t1,1736
    addiu $t2,$t2,-1
    bnez $t2,flightBlitRow
    nop
    li $a0,45
    li $v0,32
    syscall
    addiu $s0,$s0,1
    b flightFrame
    nop
flightDone:
    lw $ra,0($sp)
    lw $s0,4($sp)
    lw $s1,8($sp)
    addiu $sp,$sp,12
    jr $ra
    nop
.data
flightOffsets: .byte 3,7,12,15,12,7,3,0,-1
.text
