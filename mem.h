#pragma once

typedef unsigned char byte;     // 1 байт = 8 бит
typedef unsigned short word;    // 1 слово = 16 бит
typedef word address;           // адресуем 64 Мб

// определим память без регистров устройств
#define MEMSIZE (56*1024)

// RAM
extern word mem[MEMSIZE];

// функции чтения и записи в байт и слово
void b_write (address adr, byte val);
byte b_read (address adr);
void w_write (address adr, word val);
word w_read (address adr);

void test_mem();
