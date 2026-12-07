#include <stdint.h>
#include <stddef.h>

#ifdef __linux__
#error "error - [USE A -ix86-elf COMPILER]"
#endif

#ifndef __i386__
#error "error - [USE A -ix86-elf COMPILER]"
#endif

#define VGA_WIDTH   80
#define VGA_HEIGHT  25
#define VGA_MEMORY  0xB8000

#define	VGA_COLOR_BLACK 0
#define VGA_COLOR_BLUE 1
#define VGA_COLOR_GREEN 2
#define VGA_COLOR_CYAN 3
#define VGA_COLOR_RED 4
#define VGA_COLOR_MAGENTA 5
#define VGA_COLOR_BROWN 6
#define VGA_COLOR_LIGHT_GREY 7
#define VGA_COLOR_DARK_GREY 8
#define VGA_COLOR_LIGHT_BLUE 9
#define VGA_COLOR_LIGHT_GREEN 10
#define VGA_COLOR_LIGHT_CYAN 11
#define VGA_COLOR_LIGHT_RED 12
#define VGA_COLOR_LIGHT_MAGENTA 13
#define VGA_COLOR_LIGHT_BROWN 14
#define VGA_COLOR_WHITE 15

#define FGC VGA_COLOR_GREEN
#define BGC VGA_COLOR_BLACK

uint8_t terminal_row = 0;
uint8_t terminal_col = 0;
volatile uint16_t* vga_buffer = (uint16_t*) VGA_MEMORY;

// int the vga buffer at 0xB8000 is defined such that the cpu print the stuff there on the VGA screen
// each character is defined by a 16-bit array such that the - 
// *Last 8 bits are the character to be printed
// *First 4 are the Background color
// *Next 4 are the foreground color

void terminal_clear(uint8_t color){
	for(int i=0;i<VGA_HEIGHT;i++){
		for(int j=0;j<VGA_WIDTH;j++){
			vga_buffer[VGA_WIDTH*i + j] = (' ' | FGC<<8 | BGC<<12);
		}
	}
}
void vga_putthis(uint8_t character){
	vga_buffer[terminal_row * VGA_WIDTH + terminal_col] = (character | FGC<<8 | BGC<<12);
	terminal_col++;
	if(terminal_col == VGA_WIDTH){
		terminal_col=0;
		terminal_row++;
		if(terminal_row==VGA_HEIGHT){
			terminal_row=0;
		}
	}
}
size_t strlen(char* string){
	size_t len=0;
	while(string[len] != '\0'){
		len++;
	}
	return len;
}
void putstring(char* string,size_t size){
	for(int i=0;i<size;i++){
		vga_putthis(string[i]);
	}
}
void kernel_main(){
	size_t size = strlen("*               @@@           @@@           NN  N  NNNN  NNNN NN  N           |*");

	terminal_clear(0);


	putstring("*               @@@           @@@           NN  N  NNNN  NNNN NN  N           |*",size);
	putstring("*               @@@           @@@           NN  N  NNNN  NNNN NN  N           |*",size);
	putstring("*            @@@@@@@  @@@@@ @@@@@@@@        N N N  NNNN  N  N N N N           |*",size);
	putstring("*         @@@@@@   @@@@@@@@@@@   @@@@@@     N  NN  N     N  N N  NN           |*",size);
	putstring("*       @@@@@@      @@ @@  @     @@@@@@@    N   N  NNNN  NNNN N   N           |*",size);
	putstring("*       @@@  @@@       @@        @@@ @@@      NNNN                            |*",size);
	putstring("*       @@@  @@@@@@@@@@@@@@@@@@@@@@@ @@@      N                               |*",size);
	putstring("*       @@@        @@@@@@@@@@@       @@@      N NN  NNNN NNNNN  NNNNN NNNN    |*",size);
	putstring("*         @@@ @@                 @  @@@       N  N  N    NNNNN  NNNNN N  N    |*",size);
	putstring("*         @@@    @@ @@@  @@@  @     @@@       NNNN  N    NNNNN  NNNNN N  N    |*",size);
	putstring("*         @@@   @              @@   @@@     ------------------------------    |*",size);
	putstring("*         @@@   @  @  @  @@ @@ @@   @@@                                       |*",size);
	putstring("*          @@@@@                 @@@@       And it works                      |*",size);
	putstring("*            @@@@@@@@@@@@@@@@@@@@@@@            fuck yea                      |*",size);
	putstring("*             @@@@@@@@@@@@@@@@@@@@                            ICECUBE_1312    |*",size);
	putstring("*                                         This is flowey btw                  |*",size);
	putstring("*            MMMMMMM        MMMMMMMM                                          |*",size);
	putstring("*            MMMMMMMMM hh  MMMMMMMMM                                          |*",size);
	putstring("*                      hhhh                                                   |*",size);
	putstring("*                     hhh                                                     |*",size);
	putstring("*                     h                                                       |*",size);
}
