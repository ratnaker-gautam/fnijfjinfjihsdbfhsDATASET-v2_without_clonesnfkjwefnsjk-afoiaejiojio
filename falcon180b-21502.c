//Falcon-180B DATASET v1.0 Category: Error handling ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000

typedef enum {
    NO_ERROR,
    FILE_OPEN_ERROR,
    FILE_READ_ERROR,
    MEMORY_ALLOCATION_ERROR
} error_t;

error_t process_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", filename);
        return FILE_OPEN_ERROR;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (strlen(line) > 0 && line[strlen(line) - 1] == '\n') {
            line[strlen(line) - 1] = '\0';
        }
        printf("Line: %s\n", line);
    }

    if (fclose(file)!= 0) {
        printf("Error: Could not close file %s\n", filename);
        return FILE_READ_ERROR;
    }

    return NO_ERROR;
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    error_t result = process_file(filename);

    switch (result) {
        case NO_ERROR:
            printf("File processed successfully\n");
            break;
        case FILE_OPEN_ERROR:
            printf("Error: Could not open file %s\n", filename);
            break;
        case FILE_READ_ERROR:
            printf("Error: Could not read file %s\n", filename);
            break;
        default:
            printf("Unknown error occurred\n");
            break;
    }

    return result;
}