//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_SIZE 1000000 // 1MB
#define MAX_STRING_SIZE 1024 // 1KB
#define VIRUS_SIGNATURE "I love you"
#define VIRUS_LENGTH 11

int is_virus(char *string) {
    return!strcmp(string, VIRUS_SIGNATURE);
}

void scan_file(char *filename) {
    FILE *file;
    char buffer[MAX_STRING_SIZE];
    int file_size = 0;
    int virus_count = 0;

    file = fopen(filename, "rb");
    if (file == NULL) {
        printf("Error: Could not open file '%s'\n", filename);
        return;
    }

    while (fread(buffer, sizeof(char), MAX_STRING_SIZE, file) > 0) {
        file_size += MAX_STRING_SIZE;
        buffer[MAX_STRING_SIZE - 1] = '\0'; // null terminate the buffer

        char *token = strtok(buffer, " \t\r\n");
        while (token!= NULL) {
            if (is_virus(token)) {
                virus_count++;
            }
            token = strtok(NULL, " \t\r\n");
        }
    }

    if (virus_count > 0) {
        printf("Virus found in file '%s'\n", filename);
    } else {
        printf("File '%s' is clean\n", filename);
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    scan_file(argv[1]);

    return 0;
}