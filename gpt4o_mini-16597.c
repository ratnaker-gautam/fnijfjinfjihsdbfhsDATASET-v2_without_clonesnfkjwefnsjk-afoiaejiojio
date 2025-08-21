//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

void handle_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void read_from_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        handle_error("Failed to open file");
    }

    char buffer[MAX_BUFFER_SIZE];
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        printf("%s", buffer);
    }

    if (ferror(file)) {
        handle_error("Error reading from file");
    }

    if (fclose(file) != 0) {
        handle_error("Failed to close file");
    }
}

void write_to_file(const char *filename, const char *content) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        handle_error("Failed to open file for writing");
    }

    if (fprintf(file, "%s", content) < 0) {
        handle_error("Error writing to file");
    }

    if (fclose(file) != 0) {
        handle_error("Failed to close file");
    }
}

void append_to_file(const char *filename, const char *content) {
    FILE *file = fopen(filename, "a");
    if (!file) {
        handle_error("Failed to open file for appending");
    }

    if (fprintf(file, "%s", content) < 0) {
        handle_error("Error appending to file");
    }

    if (fclose(file) != 0) {
        handle_error("Failed to close file");
    }
}

void copy_file(const char *src_filename, const char *dest_filename) {
    FILE *src_file = fopen(src_filename, "r");
    if (!src_file) {
        handle_error("Failed to open source file");
    }

    FILE *dest_file = fopen(dest_filename, "w");
    if (!dest_file) {
        fclose(src_file);
        handle_error("Failed to open destination file");
    }

    char buffer[MAX_BUFFER_SIZE];
    while (fgets(buffer, sizeof(buffer), src_file) != NULL) {
        if (fprintf(dest_file, "%s", buffer) < 0) {
            fclose(src_file);
            fclose(dest_file);
            handle_error("Error writing to destination file");
        }
    }

    if (ferror(src_file)) {
        fclose(src_file);
        fclose(dest_file);
        handle_error("Error reading from source file");
    }

    if (fclose(src_file) != 0) {
        handle_error("Failed to close source file");
    }
    
    if (fclose(dest_file) != 0) {
        handle_error("Failed to close destination file");
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];

    // Writing content to the file
    const char *content = "This is a test of file operations.\n";
    write_to_file(filename, content);

    // Appending more content
    const char *additional_content = "Appending some additional content.\n";
    append_to_file(filename, additional_content);

    // Reading from the file
    printf("\nContents of the file:\n");
    read_from_file(filename);

    // Copying to a new file
    const char *copy_filename = "copy_of_file.txt";
    copy_file(filename, copy_filename);
    
    // Notify user about the copy action
    printf("\nFile has been copied to %s.\n", copy_filename);

    return EXIT_SUCCESS;
}