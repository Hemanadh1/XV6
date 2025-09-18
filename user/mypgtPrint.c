#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
// int arrGlobal[10000];
int main(int argc, char *argv[]) {
    // Call the system call to print the page table
    int arrLocal[10000];
for(int i=0;i<1000;i++)
{
    arrLocal[i]=0;
}
arrLocal[0]=arrLocal[99];


    pgtPrint();

    // Exit the program
    exit(0);  
}
