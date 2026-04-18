#include <assert.h>
#include <stdio.h>

#include "mem.h"
#include "logger.h"

static word mem[MEMSIZE];
word reg[REGSIZE];

void b_write (address adr, byte val)
{
    // пишем значение (байт) val по адресу adr
    
    // находим адрес слова, в котором этот байт расположен
    address wadr = adr & ~1;
    word w = val;
    word mask = 0xFF00;
    if (adr & 1) {
        w = w << 8;
        mask = 0x00FF;
    }
    mem[wadr] = (mem[wadr] & mask) | w;
}

byte b_read (address adr)
{
    // читаем байт по адресу adr и возвращаем его
    
    // находим адрес слова, в котором этот байт расположен
    address wadr = adr & ~1;
    word w = mem[wadr];
    return ((adr & 1) ? (w >> 8) : w) & 0xFF;
}

void w_write (address adr, word val)
{
    // пишем значение (слово) val по адресу adr
    // на адресах от 0 до 7 считаем, что адресуются регистры, а не RAM

    if (adr < REGSIZE) {
        // пишем в регистр
        reg[adr] = val;
    }
    else {
        // пишем в RAM
        assert((adr & 1) == 0);
        mem[adr] = val;
    }
}

word w_read (address adr)
{
    // читаем слово по адресу adr и возвращаем его
    // на адресах от 0 до 7 считаем, что адресуются регистры, а не RAM

    // регистры
    if (adr < REGSIZE) {
        return reg[adr];
    }
    // RAM
    assert((adr & 1) == 0);
    return mem[adr] & 0xFFFF;
}

void reg_dump()
{
    trace(TRACE, "-------------------------------\n");
    trace(TRACE, "r0=%06o ", reg[0]);
    trace(TRACE, "r2=%06o ", reg[2]);
    trace(TRACE, "r4=%06o ", reg[4]);
    trace(TRACE, "sp=%06o ", reg[6]);
    trace(TRACE, "\n");
    trace(TRACE, "r1=%06o ", reg[1]);
    trace(TRACE, "r3=%06o ", reg[3]);
    trace(TRACE, "r5=%06o ", reg[5]);
    trace(TRACE, "pc=%06o ", reg[7]);
    trace(TRACE, "\n");
}

void test_mem_one(address adr, word expected_word, byte expected_byte1, byte expected_byte0)
{
    // Набор тестов для одного набора ожидаемых данных
    word wres;
    byte bres0, bres1;

    // 1. Записываем слово, читаем слово
    w_write(adr, expected_word);
    wres = w_read(adr);
    trace(DEBUG, "Write word, read word:\n"
        "wres         =%04hx\n" 
        "expected_word=%04hx\n\n", wres, expected_word
    );
    assert(wres == expected_word);
    adr += 2;

    // 2. Записываем байт, читаем байт. По четному и нечетному адресу.
    b_write(adr, expected_byte0);
    bres0 = b_read(adr);
    trace(DEBUG, "Write byte, read byte:\n"
        "bres0          = %02hhx\n" 
        "expected_byte0 = %02hhx\n\n", bres0, expected_byte0
    );   
    assert (bres0 == expected_byte0);

    adr++;

    b_write(adr, expected_byte1);
    bres1 = b_read(adr);
    trace(DEBUG, "Write byte, read byte:\n"
        "bres1          = %02hhx\n" 
        "expected_byte1 = %02hhx\n\n", bres1, expected_byte1
    );   
    assert (bres1 == expected_byte1);

    adr++;

    // 3. Пишем слово, читаем два байта
    w_write(adr, expected_word);
    bres0 = b_read(adr);
    bres1 = b_read(adr + 1);
    trace(DEBUG, "Write word, read bytes:\n"
        "bres 1 and 0  = %02hhx%02hhx\n" 
        "expected_word = %04hx\n\n", bres1, bres0, expected_word
    );
    assert(bres1 == expected_byte1);
    assert(bres0 == expected_byte0);

    adr += 2;
    
    // 4. Пишем 2 байта, читаем слово
    b_write(adr, expected_byte0);
    b_write(adr + 1, expected_byte1);
    wres = w_read(adr);
    trace(DEBUG, "Write bytes, read word:\n"
        "wres           = %04hx\n"
        "expected_bytes = %02hhx%02hhx\n\n", wres, expected_byte1, expected_byte0
    );
    assert (wres == expected_word);

    trace(DEBUG, "-------------------------------\n\n");
}

void test_mem()
{
    test_mem_one(10,  0x0a0b, 0x0a, 0x0b);   // положительные числа
    test_mem_one(20, 0xa1b2, 0xa1, 0xb2);    // отрицательные числа
    test_mem_one(10,  0xa1b2, 0xa1, 0xb2);   // по тем же адресам числа пишутся без "грязи" 
}
