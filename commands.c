#include <stdlib.h>

#include "commands.h"
#include "mem.h"
#include "logger.h"

// все функции без аргументов, их аргументы находятся в глобальных переменных
struct SSDD ss, dd;

void do_unknown() {}

void do_add() {
    w_write(dd.adr, ss.val + dd.val);
}

void do_sub() {
    w_write(dd.adr,  - ss.val + dd.val);
}

void do_halt() {
    trace(TRACE, "\nTHE END!\n");
    reg_dump();
    exit(0);
}

void do_mov() {
    w_write(dd.adr, ss.val);
}

// список всех команд, пишем внизу из-за моей лени написать все прототипы
Command commands[] = {
    {.mask=0170000, .opcode=0060000, .name="add",  .do_command=do_add,  .argument = HAS_SS | HAS_DD},
    {.mask=0177777, .opcode=0000000, .name="halt", .do_command=do_halt, .argument = NO_ARGUMENTS},
    {.mask=0170000, .opcode=0010000, .name="mov",  .do_command=do_mov,  .argument = HAS_SS | HAS_DD},
    {.mask=0170000, .opcode=0160000, .name="sub",  .do_command=do_sub,  .argument = HAS_SS | HAS_DD},

    // это должно быть последней командой в списке
    {.mask=0, .opcode=0, .name="unknown",  .do_command=do_unknown, .argument = NO_ARGUMENTS},
};
