# Line-oriented terminal entry for Play.command --console.
.text
    sw $zero,liveConsole
    j main
.include "main.asm"
