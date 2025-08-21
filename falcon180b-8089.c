//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 1000000 // Maximum file size to scan (in bytes)
#define VIRUS_SIGNATURE "EVIL_VIRUS" // Virus signature to search for

void scan_file(FILE *file, char *filename) {
    char buffer[1024]; // Buffer to read file in chunks
    int bytes_read;
    int file_size = 0;
    int virus_found = 0;

    while ((bytes_read = fread(buffer, sizeof(char), sizeof(buffer), file)) > 0) {
        file_size += bytes_read;

        if (file_size > MAX_FILE_SIZE) {
            printf("Error: File %s is too large to scan.\n", filename);
            exit(1);
        }

        for (int i = 0; i < bytes_read - strlen(VIRUS_SIGNATURE); i++) {
            if (memcmp(buffer + i, VIRUS_SIGNATURE, strlen(VIRUS_SIGNATURE)) == 0) {
                printf("Virus found in file %s!\n", filename);
                virus_found = 1;
                break;
            }
        }
    }

    if (!virus_found) {
        printf("File %s is clean.\n", filename);
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        printf("Error: Could not open file %s.\n", argv[1]);
        exit(1);
    }

    scan_file(file, argv[1]);

    return 0;
}