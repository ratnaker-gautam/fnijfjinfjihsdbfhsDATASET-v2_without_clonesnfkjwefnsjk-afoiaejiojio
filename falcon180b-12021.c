//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_SIZE (1024 * 1024 * 10) // 10MB

typedef struct {
    char *name;
    char *extension;
    int is_infected;
} FileInfo;

void scan_file(const char *filename, FileInfo *file_info) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("Error: Failed to open file '%s'\n", filename);
        exit(1);
    }

    char buffer[MAX_FILE_SIZE];
    int file_size = 0;
    while (fread(buffer + file_size, 1, MAX_FILE_SIZE - file_size, fp) > 0) {
        file_size += fread(buffer + file_size, 1, MAX_FILE_SIZE - file_size, fp);
    }

    fclose(fp);

    if (file_size == 0) {
        printf("Error: File '%s' is empty\n", filename);
        exit(1);
    }

    for (int i = 0; i < file_size; i++) {
        char c = tolower(buffer[i]);
        if (c == 'e' || c == 'x' || c == 'd' || c == 'c' || c == 'b' || c == 'a') {
            printf("Error: File '%s' is infected with virus '%c'\n", filename, c);
            file_info->is_infected = 1;
            break;
        }
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        exit(1);
    }

    FileInfo file_info = {0};
    scan_file(argv[1], &file_info);

    printf("Scanning '%s'...\n", argv[1]);
    if (file_info.is_infected) {
        printf("Error: File '%s' is infected with virus\n", argv[1]);
    } else {
        printf("Success: File '%s' is clean\n", argv[1]);
    }

    return 0;
}