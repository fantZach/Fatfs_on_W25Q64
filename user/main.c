#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "W25Q64_Drive.h"
#include "ff.h"
#include <stdio.h>


#include "diskio.h"

void fs_chipErase(void) {
	W25Q64_EraseChip();
}

void fs_test(void) {
	static FATFS fs; 
	static FIL fil;
	static BYTE work[FF_MAX_SS];

	FRESULT res = f_mount(&fs, "0:", 1);
	if (res == FR_NO_FILESYSTEM) {
		res = f_mkfs("0:", 0, work, sizeof(work));
		if (res) {
			printf("fs init error.\n");
			return;
		} else {
			printf("fs init success.\n");

			res = f_mount(&fs, "0:", 1);
			if (res) {
				printf("fs mount error0.\n");
				return;
			}
		} 
	} else if (res) {
		printf("fs mount error1.\n");
		return;
	}

	printf("fs mount success.\n");
	res = f_open(&fil, "0:/test.txt", FA_CREATE_ALWAYS | FA_WRITE);
	if (res != FR_OK) {
		printf("file open error.\n");
		return;
	}

	static UINT bytes_written;
	res = f_write(&fil, "Hello, this is fs.\n", 20, &bytes_written);
	if (res) {
		printf("file write error.\n");
		return;
	}

	printf("correctively.\n");

	f_close(&fil);
}


int main(void)
{
	OLED_Init();
	OLED_Clear();
	W25Q64_Init();
	

	fs_chipErase();
	fs_test();
	OLED_Clear();

	static FIL fs;
	f_open(&fp, "0:/test.txt", )
	
	while (1) {
		
	}
}
