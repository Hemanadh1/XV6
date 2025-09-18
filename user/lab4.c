#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"

#define BLOCK_SIZE 512

int main(int argc, char *argv[])
{
    // Check if correct number of arguments provided
    if (argc != 4)
    {
        fprintf(1, "Usage: createfile <fileName> <fileSize> <rollNo>\n");
        exit(0);
    }

    // Extract fileName, fileSize, and rollNo from arguments
    char *fileName = argv[1];
    int fileSize = atoi(argv[2]);
    char *rollNo = argv[3];

    // Open the file
    int fd = open(fileName, O_CREATE | O_RDWR);
    if (fd < 0)
    {
        fprintf(1, "Error: Unable to open or create file\n");
        exit(0);
    }

    // Allocate disk blocks and write rollNo in each block
    int i;
    char buf[BLOCK_SIZE];
    int blocks = (fileSize + BLOCK_SIZE - 1) / BLOCK_SIZE;
    int len_rollNo = strlen(rollNo);
    for (i = 0; i < blocks; i++)
    {
        memset(buf, '\0', BLOCK_SIZE);
        int start_index = i * BLOCK_SIZE;
        int remaining_len = len_rollNo - start_index;
        int copy_len = remaining_len > BLOCK_SIZE ? BLOCK_SIZE : remaining_len;
        memcpy(buf, rollNo + start_index, copy_len);
        write(fd, buf, BLOCK_SIZE);
    }
    // Close the file
    close(fd);

    // Re-open the file to get inode number and print block numbers and contents
    fd = open(fileName, O_RDWR);
    if (fd < 0)
    {
        fprintf(1, "Error: Unable to reopen file\n");
        exit(0);
    }

    // Get inode number
    struct stat st;
    if (fstat(fd, &st) < 0)
    {
        fprintf(1, "Error: Unable to get file information\n");
        exit(0);
    }
    fprintf(1, "Inode number: %d\n", st.ino);

    // Print block numbers and contents
    for (i = 0; i < blocks; i++)
    {
        fprintf(1, "Block number: %d\n", i);
        memset(buf, '\0', BLOCK_SIZE);
        // Read block contents
        int bytes_read = read(fd, buf, BLOCK_SIZE);
        // Print block contents
        fprintf(1, "Block contents: ");
        // Print block contents directly in the loop
        int j;
        for (j = 0; j < bytes_read; j++)
        {
            if (buf[j] == '\0')
                break;
            fprintf(1, "%c", buf[j]);
        }
        fprintf(1, "\n");
    }

    // Close the file
    close(fd);

    exit(0);
}
