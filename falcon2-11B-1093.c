//Falcon2-11B DATASET v1.0 Category: File Synchronizer ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 10000

int main(int argc, char *argv[])
{
    char file1[MAX_FILE_SIZE], file2[MAX_FILE_SIZE];
    FILE *f1, *f2;
    int size1, size2, diff;

    if (argc!= 3) {
        fprintf(stderr, "Usage: %s <file1> <file2>\n", argv[0]);
        return 1;
    }

    f1 = fopen(argv[1], "rb");
    f2 = fopen(argv[2], "rb");

    if (f1 == NULL || f2 == NULL) {
        perror("Error opening file");
        return 1;
    }

    fseek(f1, 0, SEEK_END);
    fseek(f2, 0, SEEK_END);

    size1 = ftell(f1);
    size2 = ftell(f2);

    if (size1!= size2) {
        fprintf(stderr, "Files are of different sizes\n");
        return 1;
    }

    fseek(f1, 0, SEEK_SET);
    fseek(f2, 0, SEEK_SET);

    diff = size1 - MAX_FILE_SIZE;
    if (diff > 0) {
        size1 -= diff;
        size2 -= diff;
    }

    if (size1!= size2) {
        fprintf(stderr, "Files have different lengths\n");
        return 1;
    }

    memset(file1, 0, sizeof(file1));
    memset(file2, 0, sizeof(file2));

    while (fread(file1, 1, size1, f1) == size1) {
        if (fread(file2, 1, size2, f2) == size2) {
            if (strcmp(file1, file2)!= 0) {
                fprintf(stderr, "Files are not identical\n");
                return 1;
            }
        } else {
            fprintf(stderr, "Error reading file2\n");
            return 1;
        }
    }

    fclose(f1);
    fclose(f2);
    return 0;
}