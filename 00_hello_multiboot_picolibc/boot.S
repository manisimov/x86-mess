/* Multiboot header (https://www.gnu.org/software/grub/manual/multiboot/multiboot.html) */
.set ALIGN,    1<<0
.set MEM_INFO, 1<<1
.set FLAGS, (ALIGN | MEM_INFO)
.set MAGIC, 0x1BADB002
.set CHECKSUM, (-(MAGIC + FLAGS))

.section .multiboot
.align 4
.long MAGIC
.long FLAGS
.long CHECKSUM

/* 16 KiB stack */
.set STACK_SIZE, 16384
.section .bss
.align 16
.lcomm stack_memory, STACK_SIZE
.set stack_top, stack_memory + STACK_SIZE

.section .text
.global _start
.type _start, @function
_start:
    cli
    cld

    /* todo setup GDT and IDT */
    movl $stack_top, %esp

    pushl %ebx             /* multiboot info   */
    pushl %eax             /* multiboot magic  */
    call main

1:  hlt
    jmp 1b
.size _start, . - _start
