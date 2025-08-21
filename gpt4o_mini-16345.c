//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256

// Custom structure for Error handling
typedef struct {
    int code;
    char message[100];
} Error;

// Function prototypes
void handleError(Error err);
void writeToFile(const char *filename, const char *data);
void readFromFile(const char *filename);
void freeResources();

int main() {
    char filename[] = "example.txt";
    
    // Error handling initialization
    Error err;

    // Write some data to the file
    writeToFile(filename, "Hello, Turing!");
    
    // Attempt to read the data back from the file
    readFromFile(filename);

    // Attempt to clean up resources at the end
    freeResources();

    return 0;
}

void handleError(Error err) {
    fprintf(stderr, "Error %d: %s\n", err.code, err.message);
    exit(err.code);
}

void writeToFile(const char *filename, const char *data) {
    FILE *file = fopen(filename, "w");
    Error err;

    if (file == NULL) {
        err.code = 1;
        strcpy(err.message, "Could not open file for writing");
        handleError(err);
    }

    if (fputs(data, file) == EOF) {
        err.code = 2;
        strcpy(err.message, "Failed to write to the file");
        handleError(err);
    }

    if (fclose(file) != 0) {
        err.code = 3;
        strcpy(err.message, "Failed to close the file");
        handleError(err);
    }
}

void readFromFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    char buffer[MAX_LINE_LENGTH];
    Error err;

    if (file == NULL) {
        err.code = 4;
        strcpy(err.message, "Could not open file for reading");
        handleError(err);
    }

    while (fgets(buffer, MAX_LINE_LENGTH, file) != NULL) {
        printf("%s", buffer);
    }

    if (ferror(file)) {
        err.code = 5;
        strcpy(err.message, "Error occurred while reading the file");
        handleError(err);
    }

    if (fclose(file) != 0) {
        err.code = 6;
        strcpy(err.message, "Failed to close the file");
        handleError(err);
    }
}

void freeResources() {
    // Here one can clean up any dynamically allocated resources
    // In this case, we're not using any dynamic memory, but it's good to have it
    printf("All resources have been freed.\n");
}