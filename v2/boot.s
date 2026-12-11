.set MAGIC, 0x1BADB002

.set ALIGN_TO_PAGE, 1<<0
.set MEM_INFO, 1<<1
.set VIDEO_MODE, 1<<2
.set FLAGS, ALIGN_TO_PAGE | MEM_INFO | VIDEO_MODE

.set CHECKSUM, -FLAGS-MAGIC

.set MODE_TYPE, 0
.set WIDTH, 1920
.set HEIGHT, 1080
.set DEPTH, 32

# depth set to 32 for RGBA so we map 8 bits or one byte (0-255) for each
# Mode 0 is for the linear framebuffer mode

# 0111 aka 7, so some places directly write it as that
# also we are not setting the bit 16 as we wanna load the thingi at the default location and there is no restrictions

.section .multiboot
.align 4
.long MAGIC
.long FLAGS
.long CHECKSUM
.skip 20, 0
.long MODE_TYPE
.long WIDTH
.long HEIGHT
.long DEPTH

# in accordance with the multiboot requirements in the GNU manuals

.section .bss
.align 16
stack_bottom:
.skip 16384, 0
stack_top:

# this is out stack, things after which is : are just marking memory

.section .text
.global _start
.type _start, @function
_start:

mov $stack_top, %esp
pushl %ebx
pushl %eax

#pushing the magic num and multiboot struct pointer onto the stack to access it later in kernel_main

call kernel_main
cli
1:
hlt
jmp 1b

.size _start, . - _start

# handing over the control to the kernel by setting the _start "function", function only in name otherwise is just a memory location after which there are certain instructions to be done
# set up the stack, called the kernel_main and set up a loop then calculated the size
