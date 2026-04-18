#include <stdio.h>
#include <stdlib.h>

#include "logger.h"
#include "mem.h"

// чмтает данные из stream и записывает в память
void load_data(FILE * stream)
{
    trace(INFO, "Call %s\n", __FUNCTION__);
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
    trace(INFO, "Call %s\n", __FUNCTION__);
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


int main(int argc, char * argv[])
{
    test_mem();
    set_log_level(DEBUG);
    
    load_file(argv[1]);
    // проверим загруженный блок данных
    mem_dump(0x200, 20);
    return 0;
}