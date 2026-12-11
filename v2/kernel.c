#ifdef __linux__
#error "ERROR [USE AN ELF COMPILER]"
#endif

#ifndef __i386__
#error "ERROR [USE AN ELF COMPILER]"
#endif

#include <stddef.h>
#include <stdint.h>
#include "multiboot.h"

void kernel_main(uint32_t _magic, multiboot_info_t* _multiboot_info){
	if(_magic != 0x2BADB002){
		return;
	}
	if(!(_multiboot_info->flags && (1<<12))){
		return;
	}

	uint32_t height = _multiboot_info->framebuffer_height;
	uint32_t width = _multiboot_info->framebuffer_width;
	uint64_t addr = _multiboot_info->framebuffer_addr;

	for(int i=0;i<height;i++){
		for(int j=0;j<width;j++){

		}
	}
}

