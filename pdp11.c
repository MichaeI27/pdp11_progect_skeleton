#include <stdio.h>
#include <stdlib.h>

#include "logger.h"
#include "mem.h"
#include "commands.h"

// чмтает данные из stream и записывает в память
void load_data(FILE * stream)
{
    unsigned int i, adr, n, data;
    while(2 == fscanf(stream, "%x%x", &adr, &n)) {
        trace(DEBUG, "adr=%x n=%x\n");
        for(i = 0; i < n; i++) {
            fscanf(stream, "%x", &data);
            b_write(adr + i, data);
        }
    }
}

// Читает данные из файла filename и записывает их в память.
void load_file(const char * filename)
{
    FILE * file = fopen(filename, "r");
    if (file == NULL) {
        perror(filename);
        exit(1);
    }
    load_data(file);
    fclose(file);
}

// печатает данные из памяти от адреса adr size байт
void mem_dump(address adr, int size)
{
    word w;
    for(int i = 0; i < size; i += 2) {
        w = w_read(adr + i);
        trace(DEBUG, "%06o: %06o %04x\n", adr+i, w, w);
    }
}


struct SSDD get_mr(word w)
{
    // последние 6 бит слова w разбираем как моду и регистр
    int ireg = w & 7;       // номер регистра
    int mode = w >> 3 & 7;  // режим адресации
    struct SSDD res;

    switch(mode) {
        case 0:
            trace(TRACE, "r%d ", ireg);
            res.adr = ireg;
            res.val = reg[ireg];
            break;
        case 1:
            trace(TRACE, "(r%d) ", ireg);
            res.adr = reg[ireg];
            res.val = w_read(res.adr);
            break;
         case 2:
            res.adr = reg[ireg];
            res.val = w_read(res.adr);
            reg[ireg] += 2;
            if (ireg == 7)
                trace(TRACE, "#%o ", res.val);
            else
                trace(TRACE, "(r%d)+ ", ireg);

            break;
        default:
            trace(ERROR, "\nMode %d not implemented yet!\n", mode);
            exit(1);
    }
    return res;
}

// struct SSDD get_mr(word w)
// {
//     // последние 6 бит слова w разбираем как моду и регистр
//     int ireg = w & 7;       // номер регистра
//     int mode = w >> 3 & 7;  // режим адресации
//     struct SSDD res;
//
//     int step = (is_comand_for_bite && ireg < 6) ? 1 : 2;
//
//     switch(mode) {
//
//         case 0:
//             res.adr = ireg;
//             if (is_comand_for_bite) {
//                 char byte_val = (char)(reg[ireg] & 0xFF);
//                 res.val = (word)(short)byte_val;
//             } else {
//                 res.val = reg[ireg];
//             }
//             trace(TRACE, "r%d ", ireg);
//             break;
//
//         case 1:
//             res.adr = reg[ireg];
//             if (is_comand_for_bite) {
//                 char byte_val = (char)b_read(res.adr);
//                 res.val = (word)(short)byte_val;
//             }
//             else {
//                 res.val = w_read(res.adr);
//             }
//             trace(TRACE, "(r%d) ", ireg);
//             break;
//
//         case 2:
//             res.adr = reg[ireg];
//             if (is_comand_for_bite) {
//                 char byte_val = (char)b_read(res.adr);
//                 res.val = (word)(short)byte_val;
//             }
//             else {
//                 res.val = w_read(res.adr);
//             }
//             reg[ireg] += step;
//
//             if (ireg == 7)
//                 trace(TRACE, "#%o ", res.val);
//             else
//                 trace(TRACE, "(r%d)+ ", ireg);
//             break;
//
//         case 4:
//             reg[ireg] -= step;
//             res.adr = reg[ireg];
//             if (is_comand_for_bite) {
//                 char byte_val = (char)b_read(res.adr);
//                 res.val = (word)(short)byte_val;
//             }
//             else {
//                 res.val = w_read(res.adr);
//             }
//             trace(TRACE, "-(r%d) ", ireg);
//             break;
//
//         default:
//             trace(ERROR, "\nMode %d not implemented yet!\n", mode);
//             exit(1);
//     }
//     return res;
// }

void run(address start_adr)
{
    pc = start_adr;

    word w;     // текущее слово, которое содержит команду
    // главный цикл выполнения программы
    while(1) {
        // читаем текущее слово
        w = w_read(pc);
        // печатаем адрес и слово по этому адресу, как в листинге
        trace(TRACE, "%06o %06o: ", pc, w);
        // pc сразу же указывает на следующее неразобранное слово
        pc += 2;
        // проверим у нас слово или бит
        is_comand_for_bite = (w >> 15) & 1;
        // тут будем искать какая команда закодирована в слове w
        for(int i = 0; i < 10; i++) {
            Command cmd = commands[i];
            if ((w & cmd.mask) == cmd.opcode) {
                trace(TRACE, "%s ", cmd.name);
                if (cmd.argument & HAS_SS) {
                    ss = get_mr(w >> 6);
                }
                if (cmd.argument & HAS_DD) {
                    dd = get_mr(w);
                }

                cmd.do_command();
                trace(TRACE, "\n");
                break;
            }
        }
    }
}


int main(int argc, char * argv[])
{
    test_mem();

    load_file(argv[1]);
    // проверим загруженный блок данных
    mem_dump(0x200, 20);
    set_log_level(DEBUG);
    run(0x200);
    return 0;
}
