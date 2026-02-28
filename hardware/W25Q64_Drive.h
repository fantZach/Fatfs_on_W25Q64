#ifndef W25Q64_DRIVE_H
#define W25Q64_DRIVE_H

void W25Q64_Init(void);
uint16_t W25Q64_ReadID(void);
void W25Q64_EraseChip(void);
void W25Q64_WriteSector(uint8_t* Buffer, uint32_t Address, uint16_t Size);
void W25Q64_EraseSector(uint32_t Address);
void W25Q64_ReadSector(uint8_t* Buffer, uint32_t Address, uint16_t Size);

#endif // !W25Q64_DRIVE_H
