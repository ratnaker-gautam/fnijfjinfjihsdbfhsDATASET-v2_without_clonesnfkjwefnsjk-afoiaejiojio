//Falcon2-11B DATASET v1.0 Category: File Synchronizer ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 1000000

int main(int argc, char *argv[])
{
    FILE *file1, *file2;
    int size, i;
    char buffer[MAX_FILE_SIZE];
    char *filename1, *filename2;

    if (argc < 3)
    {
        printf("Usage: %s file1 file2\n", argv[0]);
        return 1;
    }

    filename1 = argv[1];
    filename2 = argv[2];

    file1 = fopen(filename1, "r");
    if (!file1)
    {
        printf("Error opening file '%s'\n", filename1);
        return 1;
    }

    file2 = fopen(filename2, "r");
    if (!file2)
    {
        printf("Error opening file '%s'\n", filename2);
        fclose(file1);
        return 1;
    }

    fseek(file1, 0, SEEK_END);
    fseek(file2, 0, SEEK_END);
    size = ftell(file1);
    if (size!= ftell(file2))
    {
        printf("Files are not identical in size.\n");
        fclose(file1);
        fclose(file2);
        return 1;
    }

    fseek(file1, 0, SEEK_SET);
    fseek(file2, 0, SEEK_SET);

    for (i = 0; i < size; i++)
    {
        fread(&buffer[i], 1, 1, file1);
        if (fread(&buffer[i], 1, 1, file2)!= 1)
        {
            printf("Mismatch at position %d\n", i);
            fclose(file1);
            fclose(file2);
            return 1;
        }
    }

    fclose(file1);
    fclose(file2);
    printf("Files are identical.\n");
    return 0;
}