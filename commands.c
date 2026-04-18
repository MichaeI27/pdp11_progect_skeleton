#include <stdlib.h>

#include "commands.h"
#include "mem.h"
#include "logger.h"

void do_unknown() {}

void do_add() {}

void do_halt() {
    trace(TRACE, "\nTHE END!\n");
    reg_dump();
    exit(0);
}

void do_mov() {}

// список всех команд, пишем внизу из-за моей лени написать все прототипы
Command commands[] = {
    {.mask=0170000, .opcode=0060000, .name="add",  .do_command=do_add},
    {.mask=0177777, .opcode=0000000, .name="halt", .do_command=do_halt},
    {.mask=0170000, .opcode=0010000, .name="mov",  .do_command=do_mov},

    // последняя команда обязана быть mask=0
    {.mask=0, .opcode=0, .name="unknown",  .do_command=do_unknown},
};