//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE (1024 * 1024) // 1MB
#define MAX_VIRUS_SIZE 1024 // 1KB
#define VIRUS_SIGNATURE "X5O!P%@AP[4\PZX54(P^)7CC)7}$EICAR-STANDARD-ANTIVIRUS-TEST-FILE!$H+H*"

void scan_file(char *filename) {
    FILE *fp;
    char buffer[MAX_FILE_SIZE];
    int filesize;
    int virus_size = strlen(VIRUS_SIGNATURE);
    int i;
    int found = 0;

    fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("Error: Could not open file '%s'\n", filename);
        return;
    }

    fseek(fp, 0, SEEK_END);
    filesize = ftell(fp);
    if (filesize > MAX_FILE_SIZE) {
        printf("Error: File '%s' is too large (more than 1MB)\n", filename);
        fclose(fp);
        return;
    }

    fseek(fp, 0, SEEK_SET);
    while (fread(buffer, 1, filesize, fp) == filesize) {
        for (i = 0; i < filesize - virus_size; i++) {
            if (memcmp(buffer + i, VIRUS_SIGNATURE, virus_size) == 0) {
                found = 1;
                break;
            }
        }
        if (found) {
            printf("Virus found in file '%s'\n", filename);
            break;
        }
    }

    fclose(fp);
}

int main(int argc, char *argv[]) {
    int i;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    for (i = 1; i < argc; i++) {
        scan_file(argv[i]);
    }

    return 0;
}