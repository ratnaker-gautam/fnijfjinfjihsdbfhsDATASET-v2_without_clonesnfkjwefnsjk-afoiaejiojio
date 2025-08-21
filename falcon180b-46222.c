//Falcon-180B DATASET v1.0 Category: Error handling ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_LINE_SIZE 1024

typedef enum {
    NO_ERROR = 0,
    FILE_NOT_FOUND_ERROR,
    READ_ERROR,
    WRITE_ERROR,
    ALLOCATION_ERROR,
    INVALID_ARGUMENT_ERROR,
    UNKNOWN_ERROR
} ErrorCode;

const char* get_error_message(ErrorCode code) {
    switch(code) {
        case NO_ERROR:
            return "No error occurred";
        case FILE_NOT_FOUND_ERROR:
            return "File not found";
        case READ_ERROR:
            return "Error reading from file";
        case WRITE_ERROR:
            return "Error writing to file";
        case ALLOCATION_ERROR:
            return "Error allocating memory";
        case INVALID_ARGUMENT_ERROR:
            return "Invalid argument";
        default:
            return "Unknown error";
    }
}

void handle_error(ErrorCode code, const char* message) {
    fprintf(stderr, "Error: %s\n", message);
    exit(code);
}

int main(int argc, char* argv[]) {
    FILE* file = fopen("example.txt", "r");
    if(file == NULL) {
        handle_error(FILE_NOT_FOUND_ERROR, "Could not open file");
    }

    char buffer[MAX_LINE_SIZE];
    while(fgets(buffer, MAX_LINE_SIZE, file)!= NULL) {
        printf("%s", buffer);
    }

    if(fclose(file)!= 0) {
        handle_error(WRITE_ERROR, "Error closing file");
    }

    return 0;
}