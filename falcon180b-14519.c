//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: ephemeral
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_FILE_SIZE (1024 * 1024) // 1MB
#define VIRUS_SIGNATURE "EvilVirus"
#define MAX_VIRUS_LENGTH (strlen(VIRUS_SIGNATURE))

int scan_file(char *filename) {
    FILE *fp;
    char buffer[MAX_FILE_SIZE];
    int bytes_read;
    int virus_count = 0;

    fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("Error: Failed to open file %s\n", filename);
        return 1;
    }

    while ((bytes_read = fread(buffer, 1, MAX_FILE_SIZE, fp)) > 0) {
        for (int i = 0; i < bytes_read - MAX_VIRUS_LENGTH + 1; i++) {
            if (memcmp(buffer + i, VIRUS_SIGNATURE, MAX_VIRUS_LENGTH) == 0) {
                virus_count++;
                printf("Virus found at offset %d\n", i);
            }
        }
        if (virus_count > 0) {
            break;
        }
    }

    fclose(fp);

    if (virus_count > 0) {
        printf("File %s is infected with %d viruses\n", filename, virus_count);
        return 1;
    } else {
        printf("File %s is clean\n", filename);
        return 0;
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    int result = scan_file(filename);

    return result;
}