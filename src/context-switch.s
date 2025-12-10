global process_context_switch

process_context_switch:
    mov eax, [esp + 4]        ; Ambil alamat ctx, eax = &ctx

    ; Load SEGMENT register
    mov bx, [eax + 0x2C]      ; ds
    mov ds, bx
    mov bx, [eax + 0x28]      ; es
    mov es, bx
    mov bx, [eax + 0x24]      ; fs
    mov fs, bx
    mov bx, [eax + 0x20]      ; gs
    mov gs, bx

    ; Load GENERAL & INDEX register
    mov edi, [eax + 0x00]
    mov esi, [eax + 0x04]
    mov ebp, [eax + 0x08]

    mov ebx, [eax + 0x10]
    mov edx, [eax + 0x14]
    mov ecx, [eax + 0x18]
    mov eax, [eax + 0x1C]     ; eax terakhir (overwrite aman)

    ; Setup stack untuk IRET
    ; push SS
    push dword (0x20 | 0x3)   ; GDT_USER_DATA_SELECTOR | RPL 3

    ; push ESP
    mov eax, [esp + 4]        ; reload ctx addr
    push dword [eax + 0x0C]   ; ctx.cpu.stack.esp

    ; push EFLAGS
    push dword [eax + 0x34]

    ; push CS
    push dword (0x18 | 0x3)   ; GDT_USER_CODE_SELECTOR | RPL 3

    ; push EIP
    push dword [eax + 0x30]

    iret
