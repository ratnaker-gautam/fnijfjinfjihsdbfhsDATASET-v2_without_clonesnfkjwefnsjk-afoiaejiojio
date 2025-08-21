//Gemma-7B DATASET v1.0 Category: Intrusion detection system ; Style: portable
#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <string.h>

#define MAX_THRESHOLD 5

char filename[] = "/home/user/Documents/my_file.txt";

void check_file_integrity(char *filename)
{
    struct stat stat_buf;
    int file_size = stat(filename, &stat_buf) == 0 ? stat_buf.st_size : -1;

    if (file_size < 0)
    {
        printf("Error checking file size.\n");
        return;
    }

    FILE *fp = fopen(filename, "r");
    if (fp == NULL)
    {
        printf("Error opening file.\n");
        return;
    }

    char buffer[file_size];
    fread(buffer, file_size, 1, fp);

    fclose(fp);

    int threshold = MAX_THRESHOLD;
    for (int i = 0; i < file_size && threshold > 0; i++)
    {
        if (buffer[i] != 0x1F)
        {
            threshold--;
            printf("Possible intrusion detected at character %d.\n", i);
        }
    }

    if (threshold == 0)
    {
        printf("No suspicious activity found.\n");
    }
}

int main()
{
    check_file_integrity(filename);

    return 0;
}