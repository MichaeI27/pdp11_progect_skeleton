#include "logger.h"
#include "mem.h"

int main()
{
    set_log_level(DEBUG);
    test_mem();
    return 0;
}