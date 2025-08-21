//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE (1024 * 1024) // 1 MB

void scan_file(char *filename) {
    FILE *fp;
    unsigned char buffer[MAX_FILE_SIZE];
    int filesize;

    fp = fopen(filename, "rb");
    if (!fp) {
        printf("Error: could not open file %s\n", filename);
        return;
    }

    fseek(fp, 0, SEEK_END);
    filesize = ftell(fp);
    rewind(fp);

    if (filesize > MAX_FILE_SIZE) {
        printf("Error: file %s is too large to scan\n", filename);
        fclose(fp);
        return;
    }

    fread(buffer, 1, filesize, fp);
    fclose(fp);

    int i;
    for (i = 0; i < filesize; i++) {
        if (buffer[i] == 0xE2) { // check for virus signature
            printf("Virus detected in file %s\n", filename);
            return;
        }
    }

    printf("File %s is clean\n", filename);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    scan_file(argv[1]);

    return 0;
}