;coal Fall25 BCS-3H 24L-0524 Ayan Iftikhar
; submitted to ms samin
[org 0x0100]

jmp start

; GAME VARIABLEES
carLane: db 1              ; current lane of player car, 0 left 1 center 2 right
score: dw 0                ; player score
gameRunning: db 1          ; 1 running, 0 stopped, 2 paused
scrollCounter: db 0        ; counter to control animation speed
scrollOffset: db 0         ; offset for creating scrolling effect
scoreCounter: db 0         ; counter to slow down score increment

; obstacle management
enemyLane: db 0            ; which lane the enemy is in, 0 to 2
enemyRow: db 0             ; which row the enemy is at, 0 to 24
enemyActive: db 0          ; 1 if enemy exists, 0 if not
 ;bonus management
bonusLane: db 0            ; which lane the bonus is in
bonusRow: db 0             ; which row the bonus is at
bonusActive: db 0          ; 1 if bonus exists, 0 if not
lastEnemyLane: db 0        ; remember last enemy lane to avoid overlap

; old isr addresses
oldTimer: dd 0
oldKeyboard: dd 0

; screen layout constants
SCREEN_WIDTH equ 80
SCREEN_HEIGHT equ 25
ROAD_LEFT equ 25
ROAD_WIDTH equ 30
LANE_WIDTH equ 10

; all of our text messages displayed in game
msgIntro1: db 'RACE CAR GAME', 0
msgIntro2: db 'Name: Ayan Iftikhar', 0
msgIntro3: db 'Roll No: 24L-0524', 0
msgIntro4: db 'Semester: Fall 2025', 0
msgIntro5: db 'Press SPACE to Start', 0
msgExit: db 'Exit Game? (Y/N)', 0
msgScore: db 'Score: ', 0
msgGameOver: db 'GAME OVER!', 0
msgFinalScore: db 'Final Score: ', 0

;HELPER FUNCTIONS

; clear screen, fills entire screen with light green background
clrscr:
    push es
    push ax
    push cx
    push di

    mov ax, 0xb800
    mov es, ax
    xor di, di
    mov ax, 0x2020
    mov cx, 2000
    cld
    rep stosw
    
    pop di
    pop cx
    pop ax
    pop es
    ret

; print string, displays null terminated string at specified position
; parameters pushed on stack: row, column, string offset
printstr:
    push bp
    mov bp, sp
    push es
    push ax
    push bx
    push cx
    push dx
    push si
    push di
    
    ; point es to video memory segment
    mov ax, 0xb800
    mov es, ax
    
   
    mov ax, SCREEN_WIDTH
    ; multiply by row parameter
    mul byte [bp+8]
    ; add column parameter
    add ax, [bp+6]
    ; multiply by 2
    shl ax, 1
    mov di, ax
    
    ; si points to string
    mov si, [bp+4]
    ; ah is now white on black attribute
    mov ah, 0x0F
    
.nextchar:
    ; load byte from ds:si into al, increment si
    lodsb
    ; check for null terminator
    cmp al, 0
    je .done
    ; store ax, character plus attribute at es:di
    stosw
    jmp .nextchar
    
.done:
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    pop es
    pop bp
    ; return and clean 6 bytes of parameters from stack
    ret 6

; print numbr, converts number to decimal and displays it
; parameters pushed on stack: row, column, number
printnum:
    push bp
    mov bp, sp
    push ax
    push bx
    push cx
    push dx
    push di
    push es
    
    ; get number to print
    mov ax, [bp+4]
    ; divisor for decimal conversion
    mov bx, 10
    ; cx equals digit counter
    xor cx, cx
    
.nextdigit:
    ; clear dx for division
    xor dx, dx
    ; ax equals quotient, dx equals remainder which is the digit
    div bx
    ; convert digit to ascii
    add dl, '0'
    ; save digit on stack, reverses order
    push dx
    ; count this digit
    inc cx
    ; check if quotient is 0
    test ax, ax
    ; if not, continue extracting digits
    jnz .nextdigit
    
    ; calculate screen position
    mov ax, 0xb800
    mov es, ax
    mov ax, SCREEN_WIDTH
    ; multiply by row
    mul byte [bp+8]
    ; add column
    add ax, [bp+6]
    ; multiply by 2
    shl ax, 1
    mov di, ax
    
.printloop:
    ; get digit from stack
    pop dx
    ; white on black attribute
    mov dh, 0x0F
    ; write to video memory
    mov [es:di], dx
    ; move to next character position
    add di, 2
    ; repeat cx times
    loop .printloop
    
    pop es
    pop di
    pop dx
    pop cx
    pop bx
    pop ax
    pop bp
    ret 6

; calculate screen position, converts row column to video memory offset
; input: dh equals row, dl equals column
; output: di equals offset in video memory

calcScreenPos:
    push ax
    push bx
    
    ; al equals 80
    mov al, SCREEN_WIDTH
    ; ax equals row times 80
    mul dh
    ; bx equals column
    mov bl, dl
    xor bh, bh
    ; ax equals row times 80 plus column
    add ax, bx
    ; ax equals row times 80 plus column times 2
    shl ax, 1
    ; return result in di
    mov di, ax
    
    pop bx
    pop ax
    ret

; get random number, using rtc method given in gcr
; returns: al equals random number 0 to 59
getRandom:
    push dx
    

    mov al, 0x00
   
    out 0x70, al
   
    jmp .d1
.d1:
    
    in al, 0x71
    mov ah, al
    and al, 0x0F
    shr ah, 4
    mov dl, 10
    mul dl
    add al, ah
    pop dx
    ret

; draw screen, renders scrolling terrain, road, and trees
drawScreen:
    push es
    push ax
    push bx
    push cx
    push dx
    push di
    
    ; point to video memory segment
    mov ax, 0xb800
    mov es, ax
    
    ; start at row 0
    mov dh, 0
    
.rowLoop:
    ; start at column 0
    mov dl, 0
    
    
    mov al, dh
    ; by subtracting scrolloffset, trees appear to move down
    sub al, [scrollOffset]
    ; bl equals scrolled row, used for tree pattern
    mov bl, al
    
    ; draw left terrain, 25 columns
    mov cx, ROAD_LEFT
.leftTerrain:
    ; get video memory position
    call calcScreenPos
    
    ; check if a tree should be drawn at this position
    mov al, bl
    ; wrap at 32 rows, creates repeating pattern
    and al, 0x1F
    
    ; tree 1: scrolled row 5, column 8
    cmp al, 5
    jne .checkLeftTree2
    cmp dl, 8
    je .drawLeftTree
    
.checkLeftTree2:
    ; tree 2: scrolled row 13, column 15
    cmp al, 13
    jne .checkLeftTree3
    cmp dl, 15
    je .drawLeftTree
    
.checkLeftTree3:
    ; tree 3: scrolled row 21, column 5
    cmp al, 21
    jne .checkLeftTree4
    cmp dl, 5
    je .drawLeftTree
    
.checkLeftTree4:
    ; tree 4: scrolled row 29, column 18
    cmp al, 29
    jne .normalLeft
    cmp dl, 18
    je .drawLeftTree
    
.normalLeft:
    ; green background, space character
    mov ax, 0x2020
    jmp .putLeft
    
.drawLeftTree:
    ; green background, brown tree symbol
    mov ax, 0x2006
    
.putLeft:
    ; write to video memory
    mov [es:di], ax
    ; move to next column
    inc dl
    loop .leftTerrain
    
    ; draw road, 30 columns
    mov cx, ROAD_WIDTH
.roadLoop:
    call calcScreenPos
    
    ; check if this column is a lane divider
    mov al, dl
    ; get position relative to road start
    sub al, ROAD_LEFT
    ; lane divider 1
    cmp al, 9
    je .checkDivider
    cmp al, 10
    je .checkDivider
    ; lane divider 2
    cmp al, 19
    je .checkDivider
    cmp al, 20
    je .checkDivider
    jmp .normalRoad
    
.checkDivider:
    ;  creates dashed line effect of the divider
    mov al, bl
    ; pattern repeats every 4 rows
    and al, 0x03
    ; show divider for 2 rows
    cmp al, 0
    je .drawDivider
    cmp al, 1
    je .drawDivider
    ; hide divider for other 2 rows
    jmp .normalRoad
    
.drawDivider:
    ; white vertical line character
    mov ax, 0x0F7C
    jmp .putRoad
    
.normalRoad:
    ; gray shaded block, road surface
    mov ax, 0x08B0
    
.putRoad:
    mov [es:di], ax
    inc dl
    loop .roadLoop
    
    ; draw right terrain, 25 columns
    mov cx, SCREEN_WIDTH
    sub cx, ROAD_LEFT
    sub cx, ROAD_WIDTH
.rightTerrain:
    call calcScreenPos
    
    ; check for trees, 4 trees on right side
    mov al, bl
    and al, 0x1F
    
    ; tree 5: scrolled row 3, column 60
    cmp al, 3
    jne .checkRightTree2
    cmp dl, 60
    je .drawRightTree
    
.checkRightTree2:
    ; tree 6: scrolled row 11, column 68
    cmp al, 11
    jne .checkRightTree3
    cmp dl, 68
    je .drawRightTree
    
.checkRightTree3:
    ; tree 7:scrolled row 19, column 58
    cmp al, 19
    jne .checkRightTree4
    cmp dl, 58
    je .drawRightTree
    
.checkRightTree4:
    ; tree 8: scrolled row 27, column 72
    cmp al, 27
    jne .normalRight
    cmp dl, 72
    je .drawRightTree
    
.normalRight:
    ; green grass
    mov ax, 0x2020
    jmp .putRight
    
.drawRightTree:
    ; brown tree
    mov ax, 0x2006
    
.putRight:
    mov [es:di], ax
    inc dl
    loop .rightTerrain
    
    ; move to next row
    inc dh
    cmp dh, SCREEN_HEIGHT
    ; continue if more rows remain
    jl .rowLoop
    
    pop di
    pop dx
    pop cx
    pop bx
    pop ax
    pop es
    ret

; draw car at bottom of screen
drawCar:
    push es
    push ax
    push bx
    push dx
    push di
    
    ; point to video memory
    mov ax, 0xb800
    mov es, ax
    
    ; calculate horizontal position based on lane
    mov al, [carLane]
    ; bl equals 10
    mov bl, LANE_WIDTH
    ; ax equals lane times 10
    mul bl
    ; add road offset plus centering
    add al, ROAD_LEFT + 3
    ; dl equals column position
    mov dl, al
    ; dh equals row 22, near bottom
    mov dh, SCREEN_HEIGHT - 3
    
    ; draw car body, 3 characters wide
    call calcScreenPos
    ; red solid block
    mov ax, 0x0CDB
    ; draw left part
    mov [es:di], ax
    ; draw center part
    mov [es:di+2], ax
    ; draw right part
    mov [es:di+4], ax
    
    ; draw car front, row above, lighter color
    dec dh
    call calcScreenPos
    ; red lower block
    mov ax, 0x0CDF
    mov [es:di], ax
    mov [es:di+2], ax
    mov [es:di+4], ax
    
    pop di
    pop dx
    pop bx
    pop ax
    pop es
    ret

; update obstacles moves enemy and bonus down by one row
updateObstacles:
    push ax
    
    ; update enemy car
    cmp byte [enemyActive], 1
    jne .updateBonus
    
    ; get current row
    mov al, [enemyRow]
    ; move down by 1
    inc al
    ; check if off screen
    cmp al, SCREEN_HEIGHT
    ; if yes, remove it
    jge .removeEnemy
    
    ; update position
    mov [enemyRow], al
    jmp .updateBonus
    
.removeEnemy:
    ; mark enemy as not active
    mov byte [enemyActive], 0
    
.updateBonus:
    ; update bonus
    cmp byte [bonusActive], 1
    jne .done
    
    ; get current row
    mov al, [bonusRow]
    ; move down by 1
    inc al
    ; check if off screen
    cmp al, SCREEN_HEIGHT
    jge .removeBonus
    
    ; update position
    mov [bonusRow], al
    jmp .done
    
.removeBonus:
    ; mark bonus as not active
    mov byte [bonusActive], 0
    
.done:
    pop ax
    ret

; check collision, detects if player hits enemy or collects bonus
checkCollision:
    push ax
    push bx
    
    ; player car is at row 22
    mov al, SCREEN_HEIGHT - 3
    
    ; check enemy collision
    cmp byte [enemyActive], 1
    jne .checkBonus
    
    ; get enemy row
    mov ah, [enemyRow]
    ; compare with car row
    cmp al, ah
    ; if enemy above car, no collision
    jl .checkBonus
    ; enemy is 2 rows tall
    add ah, 2
    ; check if car below enemy
    cmp al, ah
    ; if yes, no collision
    jg .checkBonus
    
    ; rows overlap, check if lanes match
    mov al, [carLane]
    cmp al, [enemyLane]
    ; different lanes equals no collision
    jne .checkBonus
    
    ; collision detected, stop game
    mov byte [gameRunning], 0
    jmp .done
    
.checkBonus:
    ; check bonus collection
    cmp byte [bonusActive], 1
    jne .done
    
    ; check if at same row
    mov al, SCREEN_HEIGHT - 3
    cmp al, [bonusRow]
    jne .done
    
    ; check if at same lane
    mov al, [carLane]
    cmp al, [bonusLane]
    jne .done
    
    ; bonus collected, add 100 points
    add word [score], 100
    ; mark bonus as not active
    mov byte [bonusActive], 0
    
.done:
    pop bx
    pop ax
    ret

; spawn obstacle, creates new enemy car and bonus
spawnObstacle:
    push ax
    push bx
    push dx
    
    ; try to spawn enemy car, only if no enemy exists
    cmp byte [enemyActive], 1
    je .tryBonus
    
    ; get random number
    call getRandom
    ; reduce to 0 to 7
    and al, 0x07
    ; 62.5 percent chance
    cmp al, 5
    jg .tryBonus
    
    ; select random lane for enemy
    call getRandom
.mod3_enemy:
    ; check if less than 3
    cmp al, 3
    jb .enemy_lane_ok
    ; subtract 3 until less than 3
    sub al, 3
    jmp .mod3_enemy
    
.enemy_lane_ok:
    ; store enemy lane
    mov [enemyLane], al
    ; remember this lane
    mov [lastEnemyLane], al
    ; start at row 0
    mov byte [enemyRow], 0
    ; mark enemy as active
    mov byte [enemyActive], 1
    
.tryBonus:
    ; try to spawn bonus, only if no bonus exists and enemy exists
    cmp byte [bonusActive], 1
    je .done
    
    ; dont spawn bonus if no enemy
    cmp byte [enemyActive], 0
    je .done
    
    ; get random number
    call getRandom
    ; reduce to 0 to 7
    and al, 0x07
    ; 62.5 percent chance to spawn
    cmp al, 5
    jg .done
    
    ; select a different lane from the enemy
    call getRandom
    ; offset by 7 for variety
    add al, 7
    
.mod3_bonus:
    ; check if less than 3
    cmp al, 3
    jb .bonus_lane_selected
    ; subtract 3 until less than 3
    sub al, 3
    jmp .mod3_bonus
    
.bonus_lane_selected:
    mov dl, al
    
    ; make sure bonus lane is different from enemy lane
    cmp dl, [lastEnemyLane]
    jne .spawn_bonus
    
    ; if same, try next lane
    inc dl
    cmp dl, 3
    jb .check_again
    mov dl, 0
    
.check_again:
    ; check again if different from enemy lane
    cmp dl, [lastEnemyLane]
    jne .spawn_bonus
    
    ; try one more lane
    inc dl
    cmp dl, 3
    jb .spawn_bonus
    mov dl, 0
    
.spawn_bonus:
    ; store bonus lane
    mov [bonusLane], dl
    ; start at row 0
    mov byte [bonusRow], 0
    ; mark bonus as active
    mov byte [bonusActive], 1
    
.done:
    pop dx
    pop bx
    pop ax
    ret

; draw obstacles, enemy car and bonus on screen
drawObstacles:
    push es
    push ax
    push bx
    push dx
    push di
    
    
    mov ax, 0xb800
    mov es, ax
    
    ; draw enemy car if active
    cmp byte [enemyActive], 1
    jne .drawBonus
    
    ; get enemy row
    mov dh, [enemyRow]
    ; calculate column position
    mov al, [enemyLane]
    mov bl, LANE_WIDTH
    ; lane times 10
    mul bl
    add al, ROAD_LEFT + 3
    mov dl, al
    
    ; draw enemy car, 3 characters wide, 2 rows tall
    call calcScreenPos
    ; blue solid block
    mov ax, 0x09DB
    ; left
    mov [es:di], ax
    ; center
    mov [es:di+2], ax
    ; right
    mov [es:di+4], ax
    
    ; draw second row
    inc dh
    call calcScreenPos
    mov ax, 0x09DB
    mov [es:di], ax
    mov [es:di+2], ax
    mov [es:di+4], ax
    
.drawBonus:
    ; draw bonus if active
    cmp byte [bonusActive], 1
    jne .done
    
    ; get bonus row
    mov dh, [bonusRow]
    ; calculate column
    mov al, [bonusLane]
    mov bl, LANE_WIDTH
    mul bl
    add al, ROAD_LEFT + 4
    mov dl, al
    
    call calcScreenPos
    ; yellow dollar symbol
    mov ax, 0x0E24
    mov [es:di], ax
    
.done:
    pop di
    pop dx
    pop bx
    pop ax
    pop es
    ret

; timer isr, updates game state and redraws screen
timerISR:
    push ax
    push ds
    
    ; set ds to code segment
    push cs
    pop ds
    
    ; only update if game is running
    cmp byte [gameRunning], 1
    jne .skip
    
    ; increment scroll counter
    inc byte [scrollCounter]
    ; scroll every 2 ticks
    cmp byte [scrollCounter], 2
    jl .skip
    
    ; reset counter
    mov byte [scrollCounter], 0
    ; scroll the screen
    inc byte [scrollOffset]
    
    ; increment score slowly, every 5 frames
    inc byte [scoreCounter]
    cmp byte [scoreCounter], 5
    jl .skipScore
    mov byte [scoreCounter], 0
    ; add 1 point
    inc word [score]
    
.skipScore:
    ; update game state
    call updateObstacles
    call spawnObstacle
    call checkCollision
    
    ; redraw everything
    call drawScreen
    call drawObstacles
    call drawCar
    
    ; draw score
    push 0
    push 60
    push msgScore
    call printstr
    
    push 0
    push 67
    push word [score]
    call printnum
    
.skip:
    
    mov al, 0x20
    out 0x20, al
    
    pop ds
    pop ax
    iret

; keyboard isr, handles arrow keys and esc
keyboardISR:
    push ax
    push ds
    
    
    push cs
    pop ds
    
  
    in al, 0x60
    
    ; only process if game is running
    cmp byte [gameRunning], 1
    jne .checkEsc
    
    ; left arrow, scan code 0x4b
    cmp al, 0x4B
    jne .checkRight
    ; already at leftmost lane
    cmp byte [carLane], 0
    je .done
    ; move left
    dec byte [carLane]
    jmp .done
    
.checkRight:
    ; right arrow, scan code 0x4d
    cmp al, 0x4D
    jne .checkEsc
    ; already at rightmost lane
    cmp byte [carLane], 2
    je .done
    ; move right
    inc byte [carLane]
    jmp .done
    
.checkEsc:
    ; esc key, scan code 0x01
    cmp al, 0x01
    jne .done
    
    ; pause game
    mov byte [gameRunning], 2
    
.done:
    ; send end of interrupt
    mov al, 0x20
    out 0x20, al
    
    pop ds
    pop ax
    iret

; main program
start:
    ; show intro screen
    call clrscr
    
    ; display race car game
    push 8
    push 32
    push msgIntro1
    call printstr
    
    ; display name
    push 11
    push 28
    push msgIntro2
    call printstr
    
    ; display roll number
    push 13
    push 29
    push msgIntro3
    call printstr
    
    ; display semester
    push 15
    push 27
    push msgIntro4
    call printstr
    
    ; display press space to start
    push 18
    push 27
    push msgIntro5
    call printstr
    
.waitSpace:
    ; wait for space key
    mov ah, 0
    int 0x16
    cmp al, ' '
    jne .waitSpace
    
    ; setup game
    call clrscr
    
    ; hook interrupts
    xor ax, ax
    mov es, ax
    
    ; save old timer interrupt
    mov ax, [es:0x08*4]
    mov [oldTimer], ax
    mov ax, [es:0x08*4+2]
    mov [oldTimer+2], ax
    
    ; save old keyboard interrupt
    mov ax, [es:0x09*4]
    mov [oldKeyboard], ax
    mov ax, [es:0x09*4+2]
    mov [oldKeyboard+2], ax
    
  
    cli
    mov word [es:0x08*4], timerISR
    mov [es:0x08*4+2], cs
    mov word [es:0x09*4], keyboardISR
    mov [es:0x09*4+2], cs
    sti
    
gameLoop:
    ; main game loop
    cmp byte [gameRunning], 1
    je gameLoop
    
    ; check if paused
    cmp byte [gameRunning], 2
    je handleExit
    
    ; game over
    jmp gameOver
    
handleExit:
    
    xor ax, ax
    mov es, ax
    cli
    mov ax, [oldKeyboard]
    mov [es:0x09*4], ax
    mov ax, [oldKeyboard+2]
    mov [es:0x09*4+2], ax
    sti
    
    ; show exit confirmation
    push 10
    push 30
    push msgExit
    call printstr
    
.waitResponse:
    ; wait for y or n
    mov ah, 0
    int 0x16
    
    cmp al, 'y'
    je exitGame
    cmp al, 'Y'
    je exitGame
    cmp al, 'n'
    je resumeGame
    cmp al, 'N'
    je resumeGame
    jmp .waitResponse
    
resumeGame:
    ; re hook keyboard interrupt
    xor ax, ax
    mov es, ax
    cli
    mov word [es:0x09*4], keyboardISR
    mov [es:0x09*4+2], cs
    sti
    
    ; resume game
    mov byte [gameRunning], 1
    call drawScreen
    call drawObstacles
    call drawCar
    jmp gameLoop
    
exitGame:
    jmp gameOver
    
gameOver:
    ; restore interrupts
    xor ax, ax
    mov es, ax
    cli
    mov ax, [oldTimer]
    mov [es:0x08*4], ax
    mov ax, [oldTimer+2]
    mov [es:0x08*4+2], ax
    mov ax, [oldKeyboard]
    mov [es:0x09*4], ax
    mov ax, [oldKeyboard+2]
    mov [es:0x09*4+2], ax
    sti
    
    ; show game over screen
    call clrscr
    
    push 10
    push 35
    push msgGameOver
    call printstr
    
    push 15
    push 32
    push msgFinalScore
    call printstr
    
    push 15
    push 47
    push word [score]
    call printnum
    
    ; wait for key
    mov ah, 0
    int 0x16
    
    ; terminate
    mov ax, 0x4c00
    int 0x21