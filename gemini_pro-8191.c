//GEMINI-pro DATASET v1.0 Category: Game ; Style: paranoid
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PARANOIA_LEVEL 99

void check_ptr(void *ptr) {
    if (ptr == NULL) {
        fprintf(stderr, "Pointer is NULL!\n");
        exit(EXIT_FAILURE);
    }
}

void check_int(int value, int min, int max) {
    if (value < min || value > max) {
        fprintf(stderr, "Integer is out of range!\n");
        exit(EXIT_FAILURE);
    }
}

void check_size(size_t size, size_t min, size_t max) {
    if (size < min || size > max) {
        fprintf(stderr, "Size is out of range!\n");
        exit(EXIT_FAILURE);
    }
}

void check_string(const char *string) {
    if (string == NULL || strlen(string) == 0) {
        fprintf(stderr, "String is empty!\n");
        exit(EXIT_FAILURE);
    }
}

void *safe_malloc(size_t size) {
    void *ptr = malloc(size);
    check_ptr(ptr);
    return ptr;
}

void *safe_realloc(void *ptr, size_t size) {
    ptr = realloc(ptr, size);
    check_ptr(ptr);
    return ptr;
}

void safe_free(void *ptr) {
    if (ptr != NULL) {
        free(ptr);
    }
}

int main(int argc, char *argv[]) {
    // Check arguments.
    check_int(argc, 2, 3);
    check_string(argv[1]);

    // Get command and argument.
    int command = atoi(argv[1]);
    char *argument = NULL;

    // Check command.
    check_int(command, 1, 10);

    // Get argument.
    if (argc == 3) {
        argument = argv[2];
        check_string(argument);
    }

    // Execute command.
    switch (command) {
    case 1:
        // Create a new file.
        FILE *file = fopen(argument, "w");
        check_ptr(file);
        fclose(file);
        break;

    case 2:
        // Open an existing file.
        file = fopen(argument, "r");
        check_ptr(file);
        fclose(file);
        break;

    case 3:
        // Read a line from a file.
        char *line = NULL;
        size_t len = 0;
        file = fopen(argument, "r");
        check_ptr(file);
        getline(&line, &len, file);
        check_ptr(line);
        free(line);
        fclose(file);
        break;

    case 4:
        // Write a line to a file.
        file = fopen(argument, "a");
        check_ptr(file);
        fprintf(file, "Hello, world!\n");
        fclose(file);
        break;

    case 5:
        // Copy a file.
        char *buffer = NULL;
        size_t bufsize = 4096;
        file = fopen(argument, "rb");
        check_ptr(file);
        FILE *outfile = fopen("copy.txt", "wb");
        check_ptr(outfile);
        while (!feof(file)) {
            buffer = safe_realloc(buffer, bufsize);
            size_t bytes_read = fread(buffer, 1, bufsize, file);
            check_size(bytes_read, 0, bufsize);
            fwrite(buffer, 1, bytes_read, outfile);
        }
        fclose(file);
        fclose(outfile);
        safe_free(buffer);
        break;

    case 6:
        // Delete a file.
        check_int(remove(argument), 0, 0);
        break;

    case 7:
        // Create a directory.
        check_int(mkdir(argument, 0755), 0, 0);
        break;

    case 8:
        // Remove a directory.
        check_int(rmdir(argument), 0, 0);
        break;

    case 9:
        // Get current working directory.
        char *cwd = getcwd(NULL, 0);
        check_ptr(cwd);
        printf("Current working directory: %s\n", cwd);
        free(cwd);
        break;

    case 10:
        // Set current working directory.
        check_int(chdir(argument), 0, 0);
        break;

    default:
        // Invalid command.
        fprintf(stderr, "Invalid command!\n");
        exit(EXIT_FAILURE);
        break;
    }

    return EXIT_SUCCESS;
}