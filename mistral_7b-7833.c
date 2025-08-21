//MISTRAL-7B DATASET v1.0 Category: File Synchronizer ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    FILE *file1, *file2;
    char buffer1[BUF_SIZE], buffer2[BUF_SIZE];
    int different = 0;

    // Check if the correct number of command line arguments is provided
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <file1> <file2>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Open the first file
    file1 = fopen(argv[1], "rb");
    if (file1 == NULL) {
        perror("Error opening file1");
        exit(EXIT_FAILURE);
    }

    // Open the second file
    file2 = fopen(argv[2], "rb");
    if (file2 == NULL) {
        perror("Error opening file2");
        fclose(file1);
        exit(EXIT_FAILURE);
    }

    // Compare the files byte by byte
    while (!feof(file1) && !feof(file2)) {
        int bytes_read1 = fread(buffer1, sizeof(char), BUF_SIZE, file1);
        int bytes_read2 = fread(buffer2, sizeof(char), BUF_SIZE, file2);

        if (bytes_read1 != bytes_read2) {
            different = 1;
            break;
        }

        if (memcmp(buffer1, buffer2, bytes_read1) != 0) {
            different = 1;
            break;
        }
    }

    // Close the files
    fclose(file1);
    fclose(file2);

    // Shocked message if the files are not identical
    if (different) {
        printf("OMG! WTF?! These files are not identical?!?!\n");
    } else {
        // Success message if the files are identical
        printf("Aww, how sweet! These files are identical!\n");
    }

    return EXIT_SUCCESS;
}