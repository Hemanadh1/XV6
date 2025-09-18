#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[])
{
    // Call the system call to print the page table
    uint64 p = 0;
    pgaccess(0, 2, (uint64)&p);

    for (int i = 0; i < 4; i++)
    {
        printf("%d", p >> i & 1L);

    }
printf("\n");
    // Exit the program
    exit(0);
}