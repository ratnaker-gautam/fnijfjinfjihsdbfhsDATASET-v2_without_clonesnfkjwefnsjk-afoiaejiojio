//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 256
#define MAX_LINE_LENGTH 1024

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    int line_number;
    char line[MAX_LINE_LENGTH];
} Metadata;

void add_metadata(Metadata* metadata, const char* file_name, int line_number, const char* line) {
    strncpy(metadata->file_name, file_name, MAX_FILE_NAME_LENGTH - 1);
    metadata->file_name[MAX_FILE_NAME_LENGTH - 1] = '\0';
    metadata->line_number = line_number;
    strncpy(metadata->line, line, MAX_LINE_LENGTH - 1);
    metadata->line[MAX_LINE_LENGTH - 1] = '\0';
}

void print_metadata(Metadata* metadata) {
    printf("File name: %s\n", metadata->file_name);
    printf("Line number: %d\n", metadata->line_number);
    printf("Line: %s\n", metadata->line);
}

int main() {
    FILE* file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    Metadata metadata;
    char line[MAX_LINE_LENGTH];
    int line_number = 1;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char* comment = strstr(line, "//");
        if (comment!= NULL) {
            comment[0] = '\0';
            add_metadata(&metadata, "example.txt", line_number, line);
        }
        line_number++;
    }

    fclose(file);

    printf("Total number of comments: %d\n", metadata.line_number);

    return 0;
}