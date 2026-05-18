#include <stdlib.h>

#include "commands.h"
#include "mem.h"
#include "logger.h"

// все функции без аргументов, их аргументы находятся в глобальных переменных
struct SSDD ss, dd;
is_comand_for_bite = 0;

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
    if (is_comand_for_bite) {
        if (dd.adr < 8) {
            w_write(dd.adr, ss.val);
        }
        else {
            b_write(dd.adr, (byte)(ss.val & 0xFF));
        }
    }
    else {
        w_write(dd.adr, ss.val);
    }
}

void do_sob() {
    word w = w_read(pc - 2);

    int num_reg = (w >> 6) & 7;
    int nn = w & 077;

    reg[num_reg]--;

    if (reg[num_reg] != 0) {
        pc = pc - 2 * nn;
        trace(TRACE, "R%d, %06o ", num_reg, pc);
    }
    else {
        trace(TRACE, "R%d, (no branch) ", num_reg);
    }
}

// список всех команд, пишем внизу из-за моей лени написать все прототипы
Command commands[] = {
    // команды со словами
    {.mask=0170000, .opcode=0060000, .name="add",  .do_command=do_add,  .argument = HAS_SS | HAS_DD},
    {.mask=0170000, .opcode=0160000, .name="sub",  .do_command=do_sub,  .argument = HAS_SS | HAS_DD},

    {.mask=0170000, .opcode=0010000, .name="mov",  .do_command=do_mov,  .argument = HAS_SS | HAS_DD},
    {.mask=0170000, .opcode=0110000, .name="movb",  .do_command=do_mov,  .argument = HAS_SS | HAS_DD},

    // общие команды
    {.mask=0170000, .opcode=0770000, .name="sob",  .do_command=do_sob,  .argument = NO_ARGUMENTS},
    {.mask=0177777, .opcode=0000000, .name="halt", .do_command=do_halt, .argument = NO_ARGUMENTS},

    // это должно быть последней командой в списке
    {.mask=0, .opcode=0, .name="unknown",  .do_command=do_unknown, .argument = NO_ARGUMENTS},
};
