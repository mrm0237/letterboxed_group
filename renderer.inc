# Shared 512 x 512 renderer adapted from Connor Burley's standalone demo.
.eqv AZURE 0xafe0fb
.eqv BLUE 0x127f99
.eqv CHARCOAL 0x101418
.eqv BLACK 0x000000
.eqv WHITE 0xffffff
.eqv ORANGE 0x90470b
.eqv CONNECT_ORANGE 0x832746
.eqv GREEN 0x143f4e
.eqv VIOLET 0x70304e
.data 0x10010000
.align 2
imageBuffer: .space 1048576     # 512 * 512 * 4 bytes, no overlap
# TEAM INTERFACE: top, left, bottom, right; each side has 3 letters.
backBuffer: .space 1048576
boardLetters: .space 13
.align 2
letterX: .word 192,256,320,128,128,128,192,256,320,384,384,384
letterY: .word 112,112,112,192,256,320,368,368,368,192,256,320
# Paths contain board indices (0..11). length bounds checked by renderer.
currentPath: .space 64                    # 16 word slots total
currentLength: .word 0
currentWord: .space 17                    # 17 bytes total, max 15 chars + NUL
.align 2
acceptedPath: .space 64                   # 16 indices total
acceptedLength: .word 0
acceptedWord: .space 17                     # 17 bytes total
.align 2
forcePresent: .word 1
edgeMasks: .space 48
edgePair: .space 8
statusText: .word 0
liveConsole: .word 1
keyMode: .word 0
keyHead: .word 0
keyTail: .word 0
keyQueue: .space 64
screenTitle: .word titleText
par: .word 2
fontScale: .word 2
# drawLine inputs: a0=x0,a1=y0,a2=x1,a3=y1; globals below.
drawColor: .word BLACK
lineDashed: .word 0           # 0 solid, 1 dashed, 4 on / 4 off
# Error text supplied by game logic; do not pass overlong/unbounded strings.
titleText: .asciiz "ENTER A WORD"
parText: .asciiz "TRY TO SOLVE IN"
parSuffix: .asciiz "WORDS"
goalHelp: .asciiz "USE ALL 12 LETTERS - SWITCH SIDES"
guiSubmit: .asciiz "ENTER: SUBMIT"
guiDeleteLabel: .asciiz "MINUS: UNDO LETTER"
clearLabel: .asciiz "1: CLEAR WORD"
restartLabel: .asciiz "0: RESTART"
mmioDelete: .asciiz "BACKSPACE: UNDO"
mmioExit: .asciiz "ESC: COMMANDS"
terminalSubmit: .asciiz "EE: SUBMIT"
terminalDelete: .asciiz "XX: UNDO LETTER"
terminalRestart: .asciiz "RR: RESTART"
command2: .asciiz "W TOP   A LEFT   S BOTTOM   D RIGHT"
command3: .asciiz "J FIRST       K MIDDLE      L LAST"
command4: .asciiz "SELECT SIDE THEN POSITION OR TYPE A WORD"
wordLabel: .asciiz "LAST WORD:"
charBuffer: .space 2
.align 2
starColors: .word 0xfff200,0xffda03,0xffd300,0xfee12b,0xeffd5f,0x777b7e
starSizes: .word 20,18,16,14,12,10
# Normalized five-point star, 10 vertices; fixed integer coordinates.
starX: .word 0,24,95,38,59,0,-59,-38,-95,-24
starY: .word -100,-32,-31,12,81,40,81,12,-31,-32
# Five-bit rows, seven rows per glyph, ASCII 32..90. Filled below.
fontData:

.byte 0,0,0,0,0,0,0 # ASCII 32

.byte 0,0,0,0,0,0,0 # ASCII 33

.byte 0,0,0,0,0,0,0 # ASCII 34

.byte 0,0,0,0,0,0,0 # ASCII 35

.byte 0,0,0,0,0,0,0 # ASCII 36

.byte 0,0,0,0,0,0,0 # ASCII 37

.byte 0,0,0,0,0,0,0 # ASCII 38

.byte 0,0,0,0,0,0,0 # ASCII 39

.byte 0,0,0,0,0,0,0 # ASCII 40

.byte 0,0,0,0,0,0,0 # ASCII 41

.byte 0,0,0,0,0,0,0 # ASCII 42

.byte 0,0,0,0,0,0,0 # ASCII 43

.byte 0,0,0,0,0,0,0 # ASCII 44

.byte 0,0,0,31,0,0,0 # ASCII 45

.byte 0,0,0,0,0,0,0 # ASCII 46

.byte 1,1,2,4,8,16,16 # ASCII 47

.byte 14,17,19,21,25,17,14 # ASCII 48

.byte 4,12,4,4,4,4,14 # ASCII 49

.byte 14,17,1,2,4,8,31 # ASCII 50

.byte 30,1,1,14,1,1,30 # ASCII 51

.byte 2,6,10,18,31,2,2 # ASCII 52

.byte 31,16,16,30,1,1,30 # ASCII 53

.byte 14,16,16,30,17,17,14 # ASCII 54

.byte 31,1,2,4,8,8,8 # ASCII 55

.byte 14,17,17,14,17,17,14 # ASCII 56

.byte 14,17,17,15,1,1,14 # ASCII 57

.byte 0,4,4,0,4,4,0 # ASCII 58

.byte 0,0,0,0,0,0,0 # ASCII 59

.byte 0,0,0,0,0,0,0 # ASCII 60

.byte 0,0,0,0,0,0,0 # ASCII 61

.byte 0,0,0,0,0,0,0 # ASCII 62

.byte 0,0,0,0,0,0,0 # ASCII 63

.byte 0,0,0,0,0,0,0 # ASCII 64

.byte 14,17,17,31,17,17,17 # ASCII 65

.byte 30,17,17,30,17,17,30 # ASCII 66

.byte 14,17,16,16,16,17,14 # ASCII 67

.byte 30,17,17,17,17,17,30 # ASCII 68

.byte 31,16,16,30,16,16,31 # ASCII 69

.byte 31,16,16,30,16,16,16 # ASCII 70

.byte 14,17,16,23,17,17,15 # ASCII 71

.byte 17,17,17,31,17,17,17 # ASCII 72

.byte 31,4,4,4,4,4,31 # ASCII 73

.byte 7,2,2,2,18,18,12 # ASCII 74

.byte 17,18,20,24,20,18,17 # ASCII 75

.byte 16,16,16,16,16,16,31 # ASCII 76

.byte 17,27,21,21,17,17,17 # ASCII 77

.byte 17,25,21,19,17,17,17 # ASCII 78

.byte 14,17,17,17,17,17,14 # ASCII 79

.byte 30,17,17,30,16,16,16 # ASCII 80

.byte 14,17,17,17,21,18,13 # ASCII 81

.byte 30,17,17,30,20,18,17 # ASCII 82

.byte 15,16,16,14,1,1,30 # ASCII 83

.byte 31,4,4,4,4,4,4 # ASCII 84

.byte 17,17,17,17,17,17,14 # ASCII 85

.byte 17,17,17,17,17,10,4 # ASCII 86

.byte 17,17,17,21,21,21,10 # ASCII 87

.byte 17,17,10,4,10,17,17 # ASCII 88

.byte 17,17,10,4,4,4,4 # ASCII 89

.byte 31,1,2,4,8,16,31 # ASCII 90

.text
# putPixel(a0=x,a1=y,a2=RGB). Clips to buffer; leaf routine.
putPixel:
    sltiu $t0,$a0,512
    beqz $t0,pixelDone
    nop
    sltiu $t0,$a1,512
    beqz $t0,pixelDone
    nop
    sll $t0,$a1,9
    addu $t0,$t0,$a0
    sll $t0,$t0,2
    la $t1,backBuffer
    addu $t0,$t0,$t1
    sw $a2,0($t0)
pixelDone:
    jr $ra
    nop

# clearScreen(a0=RGB). Writes every word after display connection.
# MARS has a one-byte keyboard receiver. Drain it between scanlines during
# expensive frame passes so ordinary typing survives a bitmap refresh.
.macro captureKey
    lw $t6,keyMode
    beqz $t6,captureDone
    nop
    lui $t7,0xffff
    lw $t6,0($t7)
    andi $t6,$t6,1
    beqz $t6,captureDone
    nop
    lw $t8,keyTail
    addiu $t9,$t8,1
    andi $t9,$t9,63
    lw $t6,keyHead
    beq $t9,$t6,captureDone
    nop
    lbu $t6,4($t7)
    sb $t6,keyQueue($t8)
    sw $t9,keyTail
captureDone:
.end_macro
clearScreen:
    la $t0,backBuffer
    li $t1,262144
clearLoop:
    andi $t6,$t1,511
    bnez $t6,clearLoopWork
    nop
    captureKey
clearLoopWork:
    sw $a0,0($t0)
    addiu $t0,$t0,4
    addiu $t1,$t1,-1
    bnez $t1,clearLoop
    nop
    jr $ra
    nop

fillRect:
    addiu $sp,$sp,-40
    sw $ra,36($sp)
    sw $s0,0($sp)
    sw $s1,4($sp)
    sw $s2,8($sp)
    sw $s3,12($sp)
    sw $s4,16($sp)
    sw $s5,20($sp)
    sw $s6,24($sp)
    sw $s7,28($sp)

# a0=x,a1=y,a2=width,a3=height; drawColor supplies RGB.
    move $s0,$a0
    move $s1,$a1
    move $s2,$a2
    move $s3,$a3
    blez $s2,rectDone
    nop
    blez $s3,rectDone
    nop
    li $s4,0
rectRow:
    li $s5,0
rectCol:
    addu $a0,$s0,$s5
    addu $a1,$s1,$s4
    lw $a2,drawColor
    jal putPixel
    nop
    addiu $s5,$s5,1
    blt $s5,$s2,rectCol
    nop
    addiu $s4,$s4,1
    blt $s4,$s3,rectRow
    nop
rectDone:

lw $s0,0($sp)
    lw $s1,4($sp)
    lw $s2,8($sp)
    lw $s3,12($sp)
    lw $s4,16($sp)
    lw $s5,20($sp)
    lw $s6,24($sp)
    lw $s7,28($sp)
    lw $ra,36($sp)
    addiu $sp,$sp,40
    jr $ra
    nop

drawLine:
    addiu $sp,$sp,-40
    sw $ra,36($sp)
    sw $s0,0($sp)
    sw $s1,4($sp)
    sw $s2,8($sp)
    sw $s3,12($sp)
    sw $s4,16($sp)
    sw $s5,20($sp)
    sw $s6,24($sp)
    sw $s7,28($sp)

# All-octant integer Bresenham. drawColor and lineDashed are inputs.
    move $s0,$a0
    move $s1,$a1
    move $s2,$a2
    move $s3,$a3
    subu $s4,$s2,$s0
    abs $s4,$s4                 # dx >= 0
    subu $s5,$s3,$s1
    abs $s5,$s5
    subu $s5,$zero,$s5          # dy <= 0
    addu $s6,$s4,$s5           # err
    li $s7,0                   # dash counter
lineLoop:
    lw $t0,lineDashed
    beqz $t0,linePlot
    nop
    andi $t0,$s7,7
    bge $t0,4,lineNext
    nop
linePlot:
    move $a0,$s0
    move $a1,$s1
    lw $a2,drawColor
    jal putPixel
    nop
lineNext:
    bne $s0,$s2,lineStep
    nop
    beq $s1,$s3,lineDone
    nop
lineStep:
    sll $t2,$s6,1              # e2 snapshot for BOTH tests
    blt $t2,$s5,lineSkipX
    nop
    addu $s6,$s6,$s5
    li $t3,-1
    bge $s0,$s2,lineMoveX
    nop
    li $t3,1
lineMoveX:
    addu $s0,$s0,$t3
lineSkipX:
    bgt $t2,$s4,lineSkipY
    nop
    addu $s6,$s6,$s4
    li $t3,-1
    bge $s1,$s3,lineMoveY
    nop
    li $t3,1
lineMoveY:
    addu $s1,$s1,$t3
lineSkipY:
    addiu $s7,$s7,1
    b lineLoop
    nop
lineDone:

lw $s0,0($sp)
    lw $s1,4($sp)
    lw $s2,8($sp)
    lw $s3,12($sp)
    lw $s4,16($sp)
    lw $s5,20($sp)
    lw $s6,24($sp)
    lw $s7,28($sp)
    lw $ra,36($sp)
    addiu $sp,$sp,40
    jr $ra
    nop

drawCircle:
    addiu $sp,$sp,-40
    sw $ra,36($sp)
    sw $s0,0($sp)
    sw $s1,4($sp)
    sw $s2,8($sp)
    sw $s3,12($sp)
    sw $s4,16($sp)
    sw $s5,20($sp)
    sw $s6,24($sp)
    sw $s7,28($sp)

# a0=cx,a1=cy,a2=radius,a3=color. Integer ring, thickness ~2px.
    move $s0,$a0
    move $s1,$a1
    move $s2,$a2
    move $s3,$a3
    mul $s6,$s2,$s2
    addiu $t0,$s2,-2
    mul $s7,$t0,$t0
    subu $s4,$zero,$s2
circleRow:
    subu $s5,$zero,$s2
circleCol:
    mul $t0,$s4,$s4
    mul $t1,$s5,$s5
    addu $t0,$t0,$t1
    bgt $t0,$s6,circleSkip
    nop
    move $a2,$s3
    bge $t0,$s7,circlePixel
    nop
    lw $a2,drawColor
circlePixel:
    addu $a0,$s0,$s5
    addu $a1,$s1,$s4
    jal putPixel
    nop
circleSkip:
    addiu $s5,$s5,1
    ble $s5,$s2,circleCol
    nop
    addiu $s4,$s4,1
    ble $s4,$s2,circleRow
    nop

lw $s0,0($sp)
    lw $s1,4($sp)
    lw $s2,8($sp)
    lw $s3,12($sp)
    lw $s4,16($sp)
    lw $s5,20($sp)
    lw $s6,24($sp)
    lw $s7,28($sp)
    lw $ra,36($sp)
    addiu $sp,$sp,40
    jr $ra
    nop

drawChar:
    addiu $sp,$sp,-40
    sw $ra,36($sp)
    sw $s0,0($sp)
    sw $s1,4($sp)
    sw $s2,8($sp)
    sw $s3,12($sp)
    sw $s4,16($sp)
    sw $s5,20($sp)
    sw $s6,24($sp)
    sw $s7,28($sp)

# a0=ASCII,a1=x,a2=y,a3=color; fontScale=1 or 2.
    blt $a0,32,charDone
    nop
    bgt $a0,90,charDone
    nop
    addiu $t0,$a0,-32
    li $t1,7
    mul $t0,$t0,$t1
    la $s0,fontData
    addu $s0,$s0,$t0
    move $s1,$a1
    move $s2,$a2
    move $s3,$a3
    li $s4,0
charRow:
    li $s5,0
charCol:
    addu $t0,$s0,$s4
    lbu $t0,0($t0)
    li $t1,4
    subu $t1,$t1,$s5
    srlv $t0,$t0,$t1
    andi $t0,$t0,1
    beqz $t0,charSkip
    nop
    lw $t2,fontScale
    mul $a0,$s5,$t2
    addu $a0,$a0,$s1
    mul $a1,$s4,$t2
    addu $a1,$a1,$s2
    move $a2,$t2
    move $a3,$t2
    sw $s3,drawColor
    jal fillRect
    nop
charSkip:
    addiu $s5,$s5,1
    blt $s5,5,charCol
    nop
    addiu $s4,$s4,1
    blt $s4,7,charRow
    nop
charDone:

lw $s0,0($sp)
    lw $s1,4($sp)
    lw $s2,8($sp)
    lw $s3,12($sp)
    lw $s4,16($sp)
    lw $s5,20($sp)
    lw $s6,24($sp)
    lw $s7,28($sp)
    lw $ra,36($sp)
    addiu $sp,$sp,40
    jr $ra
    nop

drawString:
    addiu $sp,$sp,-40
    sw $ra,36($sp)
    sw $s0,0($sp)
    sw $s1,4($sp)
    sw $s2,8($sp)
    sw $s3,12($sp)
    sw $s4,16($sp)
    sw $s5,20($sp)
    sw $s6,24($sp)
    sw $s7,28($sp)

# a0=NUL string,a1=x,a2=y,a3=color; uppercase font only.
    move $s0,$a0
    move $s1,$a1
    move $s2,$a2
    move $s3,$a3
stringLoop:
    lbu $a0,0($s0)
    beqz $a0,stringDone
    nop
    move $a1,$s1
    move $a2,$s2
    move $a3,$s3
    jal drawChar
    nop
    lw $t0,fontScale
    li $t1,6
    mul $t0,$t0,$t1
    addu $s1,$s1,$t0
    addiu $s0,$s0,1
    b stringLoop
    nop
stringDone:

lw $s0,0($sp)
    lw $s1,4($sp)
    lw $s2,8($sp)
    lw $s3,12($sp)
    lw $s4,16($sp)
    lw $s5,20($sp)
    lw $s6,24($sp)
    lw $s7,28($sp)
    lw $ra,36($sp)
    addiu $sp,$sp,40
    jr $ra
    nop

# Center footer text rendered at scale 2 (12 pixels per character).
centeredText:
    move $t0,$a0
    li $a1,256
centerScan:
    lbu $t1,0($t0)
    beqz $t1,drawString
    nop
    addiu $a1,$a1,-6
    addiu $t0,$t0,1
    b centerScan
    nop

drawPath:
    addiu $sp,$sp,-40
    sw $ra,36($sp)
    sw $s0,0($sp)
    sw $s1,4($sp)
    sw $s2,8($sp)
    sw $s3,12($sp)
    sw $s4,16($sp)
    sw $s5,20($sp)
    sw $s6,24($sp)
    sw $s7,28($sp)

# a0=word indices pointer,a1=count,a2=dashed flag.
    move $s0,$a0
    move $s1,$a1
    sw $zero,lineDashed
    li $t0,0xb53d42
    beqz $a2,pathColorSet
    nop
    li $t0,0x8645ae
pathColorSet:
    sw $t0,drawColor
    li $s2,1
    ble $s1,1,pathDone
    nop
    bgt $s1,256,pathDone
    nop
pathLoop:
    lw $t0,0($s0)
    lw $t1,4($s0)
    bgeu $t0,12,pathSkip
    nop
    bgeu $t1,12,pathSkip
    nop
    sll $t0,$t0,2
    sll $t1,$t1,2
    la $t2,letterX
    addu $t3,$t2,$t0
    lw $a0,0($t3)
    addu $t3,$t2,$t1
    lw $a2,0($t3)
    la $t2,letterY
    addu $t3,$t2,$t0
    lw $a1,0($t3)
    addu $t3,$t2,$t1
    lw $a3,0($t3)
    jal drawLine
    nop
pathSkip:
    addiu $s0,$s0,4
    addiu $s2,$s2,1
    blt $s2,$s1,pathLoop
    nop
pathDone:

lw $s0,0($sp)
    lw $s1,4($sp)
    lw $s2,8($sp)
    lw $s3,12($sp)
    lw $s4,16($sp)
    lw $s5,20($sp)
    lw $s6,24($sp)
    lw $s7,28($sp)
    lw $ra,36($sp)
    addiu $sp,$sp,40
    jr $ra
    nop

renderGame:
    addiu $sp,$sp,-40
    sw $ra,36($sp)
    sw $s0,0($sp)
    sw $s1,4($sp)
    sw $s2,8($sp)
    sw $s3,12($sp)
    sw $s4,16($sp)
    sw $s5,20($sp)
    sw $s6,24($sp)
    sw $s7,28($sp)

# Redraw from shared state. No input, validation, sleep, or win decision here.
li $a0,AZURE
jal clearScreen
nop
jal drawHarbor
nop
li $t0,3
sw $t0,fontScale
lw $a0,screenTitle
li $a1,143
li $a2,9
li $a3,BLACK
jal drawString
nop
la $a0,currentWord
li $a1,124
li $a2,47
li $a3,BLACK
jal drawString
nop
lw $t0,currentLength
mul $a0,$t0,18
addiu $a0,$a0,124
li $a1,47
li $a2,9
li $a3,21
sw $zero,drawColor
jal fillRect
nop
li $t0,2
sw $t0,fontScale
li $a0,128
li $a1,76
li $a2,256
li $a3,2
li $t0,BLACK
sw $t0,drawColor
jal fillRect
nop
li $a0,128
li $a1,112
li $a2,257
li $a3,2
li $t0,CHARCOAL
sw $t0,drawColor
jal fillRect
nop
li $a0,128
li $a1,367
li $a2,257
li $a3,2
li $t0,CHARCOAL
sw $t0,drawColor
jal fillRect
nop
li $a0,128
li $a1,112
li $a2,2
li $a3,257
li $t0,CHARCOAL
sw $t0,drawColor
jal fillRect
nop
li $a0,383
li $a1,112
li $a2,2
li $a3,257
li $t0,CHARCOAL
sw $t0,drawColor
jal fillRect
nop
# Draw each committed edge. Masks bound history storage to twelve words.
li $s5,0
historyRow:
sll $t0,$s5,2
lw $s6,edgeMasks($t0)
li $s7,0
historyBit:
andi $t0,$s6,1
beqz $t0,historyNext
nop
la $a0,edgePair
sw $s5,0($a0)
sw $s7,4($a0)
li $a1,2
li $a2,0
jal drawPath
nop
historyNext:
srl $s6,$s6,1
addiu $s7,$s7,1
bnez $s6,historyBit
nop
addiu $s5,$s5,1
blt $s5,12,historyRow
nop
la $a0,acceptedPath
lw $a1,acceptedLength
li $a2,0
jal drawPath
nop
la $a0,currentPath
lw $a1,currentLength
bgt $a1,15,renderNoCurrent
nop
li $a2,1
jal drawPath
nop
renderNoCurrent:
li $s0,0
renderLetters:
sll $s1,$s0,2
la $t0,letterX
addu $t0,$t0,$s1
lw $s2,0($t0)
la $t0,letterY
addu $t0,$t0,$s1
lw $s3,0($t0)
# Used or currently selected letter: blue circle, black letter.
li $s4,0
lw $t0,currentLength
beqz $t0,renderSelectedDone
nop
addiu $t0,$t0,-1
sll $t0,$t0,2
lw $t1,currentPath($t0)
seq $s4,$t1,$s0
lw $t0,acceptedLength
beqz $t0,renderSelectedDone
nop
addiu $t0,$t0,-1
sll $t0,$t0,2
lw $t1,acceptedPath($t0)
bne $t1,$s0,renderSelectedDone
nop
li $s4,1
renderSelectedDone:
li $t0,0xe6f5fa
beqz $s4,renderCircle
nop
li $t0,0x40adc3
renderCircle:
sw $t0,drawColor
move $a0,$s2
move $a1,$s3
li $a2,15
li $a3,CHARCOAL
jal drawCircle
nop
renderGlyph:
la $t0,boardLetters
addu $t0,$t0,$s0
lbu $a0,0($t0)
addiu $a1,$s2,-5
addiu $a2,$s3,-7
li $a3,CHARCOAL
renderLetter:
jal drawChar
nop
addiu $s0,$s0,1
blt $s0,12,renderLetters
nop
li $t0,2
sw $t0,fontScale
la $a0,wordLabel
li $a1,110
li $a2,393
li $a3,BLACK
jal drawString
nop
la $s0,acceptedWord
li $s1,238
renderHistory:
lbu $a0,0($s0)
beqz $a0,renderHistoryDone
nop
move $a1,$s1
li $a2,393
li $a3,BLACK
lbu $t0,1($s0)
bnez $t0,renderHistoryChar
nop
li $a3,BLACK
renderHistoryChar:
jal drawChar
nop
addiu $s0,$s0,1
addiu $s1,$s1,12
b renderHistory
nop
renderHistoryDone:
li $t0,2
sw $t0,fontScale
lw $a0,statusText
li $a3,0xa32e35
bnez $a0,drawFooterHint
nop
la $a0,goalHelp
li $a3,CHARCOAL
drawFooterHint:
li $a2,421
jal centeredText
nop
# Two fixed columns keep each key beside its action in all three modes.
li $t0,0xeaf6fd
sw $t0,drawColor
li $a0,18
li $a1,443
li $a2,476
li $a3,63
jal fillRect
nop
la $s0,guiSubmit
la $s1,guiDeleteLabel
la $s2,restartLabel
lw $t0,keyMode
beqz $t0,chooseRunFooter
nop
la $s1,mmioDelete
la $s2,mmioExit
b footerLabels
nop
chooseRunFooter:
lw $t0,liveConsole
bnez $t0,footerLabels
nop
la $s0,terminalSubmit
la $s1,terminalDelete
la $s2,terminalRestart
footerLabels:
move $a0,$s0
li $a1,36
li $a2,452
li $a3,0x173345
jal drawString
nop
move $a0,$s1
li $a1,266
li $a2,452
li $a3,0x173345
jal drawString
nop
la $a0,clearLabel
li $a1,36
li $a2,481
li $a3,0x173345
jal drawString
nop
move $a0,$s2
li $a1,266
li $a2,481
li $a3,0x173345
jal drawString
nop
renderFooterDone:
lw $s0,0($sp)
    lw $s1,4($sp)
    lw $s2,8($sp)
    lw $s3,12($sp)
    lw $s4,16($sp)
    lw $s5,20($sp)
    lw $s6,24($sp)
    lw $s7,28($sp)
    jal presentFrame
    nop
    lw $ra,36($sp)
    addiu $sp,$sp,40
    jr $ra
    nop

drawFailureBox:
    addiu $sp,$sp,-40
    sw $ra,36($sp)
    sw $s0,0($sp)
    sw $s1,4($sp)
    sw $s2,8($sp)
    sw $s3,12($sp)
    sw $s4,16($sp)
    sw $s5,20($sp)
    sw $s6,24($sp)
    sw $s7,28($sp)

# a0=word (<=15 chars), a1=message (<=20 chars), NUL terminated.
# Draw only. Main loop sleeps 3000ms then calls renderGame.
move $s0,$a0
move $s1,$a1
lw $s2,fontScale
li $t0,2
sw $t0,fontScale
li $a0,68
li $a1,210
li $a2,376
li $a3,84
li $t0,BLACK
sw $t0,drawColor
jal fillRect
nop
move $a0,$s0
li $a1,80
li $a2,225
li $a3,WHITE
jal drawString
nop
move $a0,$s1
li $a1,80
li $a2,257
li $a3,WHITE
jal drawString
nop
sw $s2,fontScale

lw $s0,0($sp)
    lw $s1,4($sp)
    lw $s2,8($sp)
    lw $s3,12($sp)
    lw $s4,16($sp)
    lw $s5,20($sp)
    lw $s6,24($sp)
    lw $s7,28($sp)
    jal presentFrame
    nop
    lw $ra,36($sp)
    addiu $sp,$sp,40
    jr $ra
    nop

drawStar:
    addiu $sp,$sp,-40
    sw $ra,36($sp)
    sw $s0,0($sp)
    sw $s1,4($sp)
    sw $s2,8($sp)
    sw $s3,12($sp)
    sw $s4,16($sp)
    sw $s5,20($sp)
    sw $s6,24($sp)
    sw $s7,28($sp)

# a0=accepted word count. Call only after game logic confirms all 12 used.
# Radius in logical pixels: 2=20,3=18,4=16,5=14,6=12,7+=10.
# 0/1 words use the 2-word style as an explicit fallback.
addiu $s0,$a0,-2
bgez $s0,starNonnegative
nop
li $s0,0
starNonnegative:
ble $s0,5,starIndexReady
nop
li $s0,5
starIndexReady:
sll $s0,$s0,2
la $t0,starColors
addu $t0,$t0,$s0
lw $s6,0($t0)
la $t0,starSizes
addu $t0,$t0,$s0
lw $s7,0($t0)
# Filled 5-point star: draw radial strokes along the ten boundary edges.
li $s0,0
starEdge:
addiu $t0,$s0,1
li $t1,10
rem $t0,$t0,$t1
sll $t0,$t0,2
sll $t1,$s0,2
la $t2,starX
addu $t3,$t2,$t1
lw $s1,0($t3)
addu $t3,$t2,$t0
lw $s3,0($t3)
la $t2,starY
addu $t3,$t2,$t1
lw $s2,0($t3)
addu $t3,$t2,$t0
lw $s4,0($t3)
# Scale to requested radius.
mul $s1,$s1,$s7
mul $s2,$s2,$s7
mul $s3,$s3,$s7
mul $s4,$s4,$s7
li $t0,100
div $s1,$s1,$t0
div $s2,$s2,$t0
div $s3,$s3,$t0
div $s4,$s4,$t0
# Fill radial strokes to every point on this boundary edge (100 samples).
li $s5,0
starSample:
subu $t0,$s3,$s1
mul $t0,$t0,$s5
li $t2,100
div $t0,$t0,$t2
addu $a2,$t0,$s1
addiu $a2,$a2,256
subu $t1,$s4,$s2
mul $t1,$t1,$s5
div $t1,$t1,$t2
addu $a3,$t1,$s2
addiu $a3,$a3,240
li $a0,256
li $a1,240
sw $s6,drawColor
sw $zero,lineDashed
jal drawLine
nop
addiu $s5,$s5,1
ble $s5,100,starSample
nop
addiu $s0,$s0,1
blt $s0,10,starEdge
nop

lw $s0,0($sp)
    lw $s1,4($sp)
    lw $s2,8($sp)
    lw $s3,12($sp)
    lw $s4,16($sp)
    lw $s5,20($sp)
    lw $s6,24($sp)
    lw $s7,28($sp)
    jal presentFrame
    nop
    lw $ra,36($sp)
    addiu $sp,$sp,40
    jr $ra
    nop


# Copy only changed pixels to the observable display. The first frame
# initializes the display; later frames avoid a full visible clear/redraw.
presentFrame:
    la $t0,backBuffer
    la $t1,imageBuffer
    li $t2,262144
    lw $t5,forcePresent
    sw $zero,forcePresent
presentPixel:
    andi $t6,$t2,511
    bnez $t6,presentPixelWork
    nop
    captureKey
presentPixelWork:
    lw $t3,0($t0)
    lw $t4,0($t1)
    bnez $t5,presentWrite
    nop
    beq $t3,$t4,presentNext
    nop
presentWrite:
    sw $t3,0($t1)
presentNext:
    addiu $t0,$t0,4
    addiu $t1,$t1,4
    addiu $t2,$t2,-1
    bnez $t2,presentPixel
    nop
    jr $ra
    nop

.include "sky-scenery.inc"
