//Falcon2-11B DATASET v1.0 Category: File Backup System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    if (argc!= 3)
    {
        printf("Usage: %s <source_file> <destination_file>\n", argv[0]);
        return 1;
    }

    char *source_file = argv[1];
    char *destination_file = argv[2];

    struct stat st;

    if (stat(source_file, &st) == -1)
    {
        perror("stat");
        return 1;
    }

    if (stat(destination_file, &st) == -1)
    {
        mkdir(destination_file, 0755);
    }

    FILE *source = fopen(source_file, "rb");
    if (!source)
    {
        perror("fopen");
        return 1;
    }

    FILE *destination = fopen(destination_file, "wb");
    if (!destination)
    {
        perror("fopen");
        fclose(source);
        return 1;
    }

    while (fread(destination, 1, st.st_size, source) > 0)
    {
        fflush(destination);
    }

    fclose(source);
    fclose(destination);

    printf("File backup completed successfully.\n");

    return 0;
}