// Replace the "GetMovePower" function with a custom one.
// Since a branch is inserted at the start of the function, the function is practically
// replaced with our own. The "b" instruction doesn't modify the link register, so
// execution will continue after the call to `GetMovePower` once our function returns.

.nds
.include "symbols.asm"

.definelabel RLTHook, 0x022ec474
.definelabel RFTEnemyHook, 0x022ec180
.definelabel RFTAllyHook, 0x022ebe60
.definelabel EndDungeonHook, 0x022e0328
.definelabel FreezeAnimationCheck, 0x0230464c

.open "overlay29.bin", overlay29_start
    .org GetMovePower
        // Remove the comment below to enable this example
        // b CustomGetMovePower
    .org RLTHook
        bl HandleTimeStop
    .org RFTEnemyHook
        bl HandleTimeStopEnemy
        cmp r0,#0x0
        bne 0x022ec1c8
        add r9,r9,#0x1 
        cmp r9,#0x10
        blt 0x022ec0bc
        b 0x022ec1c8
    .org RFTAllyHook
        bl HandleTimeStopAlly
        b 0x022ebec8
    .org EndDungeonHook
        bl ClearTimeStopFieldsDungeonEnd
    .org FreezeAnimationCheck
        mov r0, r7
        bl CheckForTimeStopOnAnimation
        cmp r0, #0x1
.close
