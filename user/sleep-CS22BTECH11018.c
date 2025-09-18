#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[])
{
    if (argc >= 2) // Check if there are command line arguments
    {
        int x = atoi(argv[1]); // Convert the first command line argument to an integer
        int y = x * 10;
        printf("sleeping for %d secs\n", x);
        sleep(y); // Sleep for the specified number of seconds
        printf("sleep completed\n");
    }
    else
    {
        printf("error\n"); // Print an error message if no command line argument is provided
    }

    exit(0); // Exit the program
}

