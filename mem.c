#include <assert.h>
#include <stdio.h>

#include "mem.h"
#include "logger.h"

word mem[MEMSIZE];

// void b_write (address adr, byte val)
// {
//     // пишем значение (байт) val по адресу adr
// }

// byte b_read (address adr)
// {
//     // читаем байт по адресу adr и возвращаем его
// }

void w_write (address adr, word val)
{
    // пишем значение (слово) val по адресу adr
    assert((adr & 1) == 0);
    mem[adr] = val;
}

word w_read (address adr)
{
    // читаем слово по адресу adr и возвращаем его
    assert((adr & 1) == 0);
    return mem[adr];
}

void test_mem_one(address adr, word expected_word, byte expected_byte1, byte expected_byte0)
{
    // Набор тестов для одного набора ожидаемых данных

    // 1. Записываем слово, читаем слово
    w_write(adr, expected_word);
    word wres = w_read(adr);
    trace(DEBUG, "Write word, read word:\n"
        "wres         =%04x\n" 
        "expected_word=%04x\n\n", wres, expected_word);
    assert(wres == expected_word);

}

int main()
{
    set_log_level(DEBUG);
    test_mem_one(0, 0x0a0b, 0x0a, 0x0b);

    return 0;
}