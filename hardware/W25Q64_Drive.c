#include "stm32f10x.h"                  // Device header
#include "SPI_Layer.h"

void W25Q64_Init(void)
{
    MySPI_Init();
}

void W25Q64_WaitBusy(void)
{
    MySPI_Start();
    MySPI_SwapByte(0x05); // Read Status Register
    while (MySPI_SwapByte(0x00) & 0x01); // Wait until busy bit is cleared
    MySPI_Stop();
} 

uint16_t W25Q64_ReadID(void)
{
    uint16_t ID;
    
    MySPI_Start();
    MySPI_SwapByte(0x90);
    MySPI_SwapByte(0x00);
    MySPI_SwapByte(0x00);
    MySPI_SwapByte(0x00);
    ID = MySPI_SwapByte(0x00) << 8; // Manufacturer ID
    ID |= MySPI_SwapByte(0x00); // Device ID
    MySPI_Stop();
    
    return ID;
}

void W25Q64_EraseChip(void)
{
    MySPI_Start();
    MySPI_SwapByte(0x06); // Write Enable
    MySPI_Stop();

    W25Q64_WaitBusy();
    
    MySPI_Start();
    MySPI_SwapByte(0xC7); // Chip Erase
    MySPI_Stop();

    W25Q64_WaitBusy();
}

void W25Q64_WriteSector(uint8_t* Buffer, uint32_t Address, uint16_t Size)
{
    uint8_t pages = (Size + 255) / 256; // Calculate number of pages to write
    while (pages--) {
        uint16_t BytesToWrite = (Size > 256) ? 256 : Size;

        MySPI_Start();
        MySPI_SwapByte(0x06); // Write Enable
        MySPI_Stop();
        
        MySPI_Start();
        MySPI_SwapByte(0x02); // Page Program
        MySPI_SwapByte((Address >> 16) & 0xFF);
        MySPI_SwapByte((Address >> 8) & 0xFF);
        MySPI_SwapByte(Address & 0xFF);

        for (uint16_t i = 0; i < BytesToWrite; i++) {
            MySPI_SwapByte(Buffer[i]);
        }
        
        MySPI_Stop();   

        Address += 256; // Move to the next page
        Buffer += 256; // Move buffer pointer to the next page
        Size -= 256; // Decrease remaining size
        W25Q64_WaitBusy();
    }
}

void W25Q64_ReadSector(uint8_t* Buffer, uint32_t Address, uint16_t Size) {
    MySPI_Start();
    MySPI_SwapByte(0x03); // Read Data
    MySPI_SwapByte((Address >> 16) & 0xFF);
    MySPI_SwapByte((Address >> 8) & 0xFF);
    MySPI_SwapByte(Address & 0xFF);

    for (uint16_t i = 0; i < Size; i++) {
        Buffer[i] = MySPI_SwapByte(0x00); // Read data into buffer
    }
    
    MySPI_Stop();
}

void W25Q64_EraseSector(uint32_t Address)
{
    MySPI_Start();
    MySPI_SwapByte(0x06); // Write Enable
    MySPI_Stop();

    W25Q64_WaitBusy();
    
    MySPI_Start();
    MySPI_SwapByte(0x20); // Sector Erase
    MySPI_SwapByte((Address >> 16) & 0xFF);
    MySPI_SwapByte((Address >> 8) & 0xFF);
    MySPI_SwapByte(Address & 0xFF);
    MySPI_Stop();

    W25Q64_WaitBusy();
}


