//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_ATTEMPTS 3
#define BUFFER_SIZE 100

void handle_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void get_input(char *buffer, size_t size) {
    if (fgets(buffer, size, stdin) == NULL) {
        handle_error("Failed to read input");
    }
    buffer[strcspn(buffer, "\n")] = '\0';  // Remove newline character
}

int read_integer() {
    char buffer[BUFFER_SIZE];
    int num;
    int attempts = 0;

    while (attempts < MAX_ATTEMPTS) {
        printf("Enter an integer: ");
        get_input(buffer, sizeof(buffer));

        char *endptr;
        num = strtol(buffer, &endptr, 10);

        if (endptr == buffer || *endptr != '\0') {
            printf("Invalid input. Please enter a valid integer.\n");
            attempts++;
        } else {
            return num;
        }
    }

    fprintf(stderr, "Max attempts exceeded. Exiting program.\n");
    exit(EXIT_FAILURE);
}

void write_to_file(const char *filename, int number) {
    FILE *file = fopen(filename, "a");  // Append mode
    if (file == NULL) {
        handle_error("Could not open file for writing");
    }

    if (fprintf(file, "%d\n", number) < 0) {
        fclose(file);  // Close file before exiting
        handle_error("Failed to write to file");
    }

    if (fclose(file) != 0) {
        handle_error("Failed to close file");
    }
}

void read_from_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        handle_error("Could not open file for reading");
    }

    char buffer[BUFFER_SIZE];
    printf("Contents of the file:\n");
    while (fgets(buffer, sizeof(buffer), file)) {
        printf("%s", buffer);
    }

    if (ferror(file)) {
        fclose(file);  // Close file before exiting
        handle_error("Error while reading file");
    }

    if (fclose(file) != 0) {
        handle_error("Failed to close file");
    }
}

int main() {
    const char *filename = "output.txt";
    int number;

    printf("Welcome to the Number Storage Program!\n");
    number = read_integer();
    write_to_file(filename, number);
    printf("Number %d has been written to %s.\n", number, filename);

    read_from_file(filename);
    return 0;
}