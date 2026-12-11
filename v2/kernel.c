#ifdef __linux__
#error "ERROR [USE AN ELF COMPILER]"
#endif

#ifndef __i386__
#error "ERROR [USE AN ELF COMPILER]"
#endif

#include <stddef.h>
#include <stdint.h>
#include "multiboot.h"

/*
 $1 = {flags = 6759, mem_lower = 639, mem_upper = 129920, boot_device = 3774873599, 
  cmdline = 65656, mods_count = 0, mods_addr = 0, u = {aout_sym = {tabsize = 15, 
      strsize = 40, addr = 65836, reserved = 14}, elf_sec = {num = 15, size = 40, 
      addr = 65836, shndx = 14}}, mmap_length = 144, mmap_addr = 65692, 
  drives_length = 0, drives_addr = 0, config_table = 0, boot_loader_name = 65660, 
  apm_table = 0, vbe_control_info = 66436, vbe_mode_info = 66948, vbe_mode = 16786, 
  vbe_interface_seg = 48144, vbe_interface_off = 256, vbe_interface_len = 16786, 
  framebuffer_addr = 4244635648, framebuffer_pitch = 7680, framebuffer_width = 1920, 
  framebuffer_height = 1080, framebuffer_bpp = 32 ' ', framebuffer_type = 1 '\001', {
    {framebuffer_palette_addr = 134744080, framebuffer_palette_num_colors = 2048}, {
      framebuffer_red_field_position = 16 '\020', 
      framebuffer_red_mask_size = 8 '\b', framebuffer_green_field_position = 8 '\b', 
      framebuffer_green_mask_size = 8 '\b', 
      framebuffer_blue_field_position = 0 '\000', 
      framebuffer_blue_mask_size = 8 '\b'}}}
*/
//multiboot info 
//so we have the framebuffer bits set as this as we shift the individual address in accordance iwth this to make the pixels
//its 32 bits per pixel with r-g-b with 8 bits for each (0-255) and the first 8 bits going unused (no gamma)

#define TERMINAL_GREEN (COLOR){22,150,6}

typedef struct{
	uint8_t r;
	uint8_t g;
	uint8_t b;
}COLOR;

void put_pixel(COLOR* color,uint64_t framebuffer_addr,uint32_t framebuffer_height,uint32_t framebuffer_width, int x_pos, int y_pos){
	volatile uint32_t* buffer = (volatile uint32_t*)(uintptr_t)framebuffer_addr;
	uint32_t pixel = ((color->r)<<16) | ((color->g)<<8) | ((color->b)<<0);
	buffer[y_pos * framebuffer_width + x_pos] = pixel;
}

void kernel_main(uint32_t _magic, multiboot_info_t* _multiboot_info){
	if(_magic != 0x2BADB002){
		return;
	}
	if(!(_multiboot_info->flags & (1<<12))){
		return;
	}

	uint32_t height = _multiboot_info->framebuffer_height;
	uint32_t width = _multiboot_info->framebuffer_width;
	uint64_t addr = _multiboot_info->framebuffer_addr;

	COLOR gre = TERMINAL_GREEN;

	for(int i=0;i<height;i++){
		for(int j=0;j<width;j++){
			put_pixel(&gre,_multiboot_info->framebuffer_addr,_multiboot_info->framebuffer_height,_multiboot_info->framebuffer_width,j,i);
		}
	}
}

