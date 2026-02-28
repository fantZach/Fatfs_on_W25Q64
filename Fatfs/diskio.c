/*-----------------------------------------------------------------------*/
/* Low level disk I/O module SKELETON for FatFs     (C)ChaN, 2025        */
/*-----------------------------------------------------------------------*/
/* If a working storage control module is available, it should be        */
/* attached to the FatFs via a glue function rather than modifying it.   */
/* This is an example of glue functions to attach various exsisting      */
/* storage control modules to the FatFs module with a defined API.       */
/*-----------------------------------------------------------------------*/

#include "ff.h"			/* Basic definitions of FatFs */
#include "diskio.h"		/* Declarations FatFs MAI */

/* Example: Declarations of the platform and disk functions in the project */

#if 0
#include "platform.h"
#include "storage.h"
#endif


#include "W25Q64_Drive.h"

#define SECTOR_SIZE 		4096

/* Example: Mapping of physical drive number for each drive */
#define DEV_SPI_FLASH	 	0  /* Example: Map MMC/SD card to physical drive 0 */


/*-----------------------------------------------------------------------*/
/* Get Drive Status                                                      */
/*-----------------------------------------------------------------------*/

DSTATUS disk_status (
	BYTE pdrv		/* Physical drive nmuber to identify the drive */
)
{
	switch (pdrv) {
		case DEV_SPI_FLASH : return RES_OK;
	}
	return STA_NOINIT;
}



/*-----------------------------------------------------------------------*/
/* Inidialize a Drive                                                    */
/*-----------------------------------------------------------------------*/

DSTATUS disk_initialize (
	BYTE pdrv				/* Physical drive nmuber to identify the drive */
)
{
	switch (pdrv) { 
		case DEV_SPI_FLASH : {
			W25Q64_Init();
			return 0;
		}
	}

	return STA_NOINIT;
}



/*-----------------------------------------------------------------------*/
/* Read Sector(s)                                                        */
/*-----------------------------------------------------------------------*/

DRESULT disk_read (
	BYTE pdrv,		/* Physical drive nmuber to identify the drive */
	BYTE *buff,		/* Data buffer to store read data */
	LBA_t sector,	/* Start sector in LBA */
	UINT count		/* Number of sectors to read */
)
{
	switch (pdrv) {
		case DEV_SPI_FLASH : {
			uint32_t Addr = sector * SECTOR_SIZE;
			for (uint32_t i = 0; i < count; i ++) {
				W25Q64_ReadSector(buff, Addr, SECTOR_SIZE);
				Addr +=  SECTOR_SIZE;
				buff += SECTOR_SIZE;
			}
			return RES_OK;
		}
	}

	return RES_PARERR;
}



/*-----------------------------------------------------------------------*/
/* Write Sector(s)                                                       */
/*-----------------------------------------------------------------------*/

#if FF_FS_READONLY == 0

DRESULT disk_write (
	BYTE pdrv,			/* Physical drive nmuber to identify the drive */
	const BYTE *buff,	/* Data to be written */
	LBA_t sector,		/* Start sector in LBA */
	UINT count			/* Number of sectors to write */
)
{
	switch (pdrv) {
		case DEV_SPI_FLASH : {
			uint32_t Addr = sector * SECTOR_SIZE;
			for (uint32_t i = 0; i < count; i ++) {
				W25Q64_EraseSector(Addr);
				W25Q64_WriteSector((uint8_t*) buff, Addr, SECTOR_SIZE);
				Addr +=  SECTOR_SIZE;
				buff += SECTOR_SIZE;
			}
			return RES_OK;
		}
	}

	return RES_PARERR;
}

#endif


/*-----------------------------------------------------------------------*/
/* Miscellaneous Functions                                               */
/*-----------------------------------------------------------------------*/

DRESULT disk_ioctl (
	BYTE pdrv,		/* Physical drive nmuber (0..) */
	BYTE cmd,		/* Control code */
	void *buff		/* Buffer to send/receive control data */
)
{
	switch (pdrv) {
		case DEV_SPI_FLASH : {
			switch (cmd) {
				case CTRL_SYNC : return RES_OK;
				case GET_SECTOR_COUNT : {*(DWORD*) buff = 2048; return RES_OK;}
				case GET_SECTOR_SIZE : {*(WORD*) buff = SECTOR_SIZE; return RES_OK;}
			}
		}
	}
	return RES_PARERR;
}

DWORD get_fattime (void)
{
    return (DWORD)(2026 - 80) << 25 |
           (DWORD)(1 + 1) << 21 |
           (DWORD)1 << 16 |
           (DWORD)1 << 11 |
           (DWORD)1 << 5 |
           (DWORD)1 >> 1;
}