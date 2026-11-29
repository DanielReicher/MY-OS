#include "io.h"
#include "lib/stdint.h"

void io_wait()
{
    outb(UNUSED_PORT, 0);
}
