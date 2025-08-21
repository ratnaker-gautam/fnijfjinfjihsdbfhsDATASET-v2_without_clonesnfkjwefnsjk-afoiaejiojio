//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char *filename;
    FILE *file;
    unsigned int checksum;
} FileInfo;

unsigned int calculate_checksum(FileInfo *file_info) {
    unsigned int checksum = 0;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file_info->file)!= NULL) {
        checksum += strlen(line);
        checksum += strlen(line) % 10;
    }
    return checksum;
}

void print_file_info(FileInfo *file_info) {
    printf("Filename: %s\n", file_info->filename);
    printf("Checksum: %u\n", file_info->checksum);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", filename);
        return 2;
    }

    FileInfo file_info = {
       .filename = filename,
       .file = file,
       .checksum = 0
    };

    file_info.checksum = calculate_checksum(&file_info);
    print_file_info(&file_info);

    fclose(file_info.file);
    free(file_info.filename);
    free(file_info.file);

    return 0;
}