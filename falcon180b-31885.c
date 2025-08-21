//Falcon-180B DATASET v1.0 Category: File handling ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_FILE_NAME_LENGTH 256

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    FILE* file_ptr;
} FILE_STRUCT;

FILE_STRUCT* open_file(char* file_name) {
    FILE_STRUCT* file = (FILE_STRUCT*) malloc(sizeof(FILE_STRUCT));

    if (file == NULL) {
        printf("Error: Memory allocation failed.\n");
        exit(1);
    }

    strcpy(file->file_name, file_name);

    file->file_ptr = fopen(file_name, "r");

    if (file->file_ptr == NULL) {
        printf("Error: File '%s' not found.\n", file_name);
        exit(1);
    }

    return file;
}

void close_file(FILE_STRUCT* file) {
    fclose(file->file_ptr);
    free(file);
}

void read_file(FILE_STRUCT* file, char* buffer, int max_length) {
    char line[MAX_LINE_LENGTH];
    int line_length = 0;

    while (fgets(line, MAX_LINE_LENGTH, file->file_ptr)!= NULL && line_length < max_length) {
        strcat(buffer, line);
        line_length += strlen(line);
    }
}

int main() {
    FILE_STRUCT* file = open_file("example.txt");

    char buffer[MAX_LINE_LENGTH];
    int buffer_length = 0;

    while (buffer_length < MAX_LINE_LENGTH) {
        read_file(file, buffer, MAX_LINE_LENGTH - buffer_length);
        printf("%s", buffer);
        buffer_length += strlen(buffer);
    }

    close_file(file);

    return 0;
}