#pragma once

#include "mem.h"

typedef struct {
    word mask;              // маска для нахождения кода команды
    word opcode;            // код команды
    char * name;            // мнемоника команды
    void (*do_command)();   // ссылка на функцию, реализующую команду 
} Command;

extern Command commands[];  // список команд
