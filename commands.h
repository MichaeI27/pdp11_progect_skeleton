#pragma once

#include "mem.h"

enum Argument {
    NO_ARGUMENTS = 0,
    HAS_SS = 1,
    HAS_DD = 1 << 1
};

typedef struct {
    word mask;              // маска для нахождения кода команды
    word opcode;            // код команды
    char * name;            // мнемоника команды
    void (*do_command)();   // ссылка на функцию, реализующую команду
    char argument;          // закодированные биты есть определенный тип аргумента или нет (см. enum Argument)
} Command;

extern Command commands[];  // список команд
extern int is_comand_for_bite; // 1, если для байт, 0 если для слов

struct SSDD {
    address adr;    // адрес аргумента
    word val;       // значение аргумента
};

extern struct SSDD ss, dd;
