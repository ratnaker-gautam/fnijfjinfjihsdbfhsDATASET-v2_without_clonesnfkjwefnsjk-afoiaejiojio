//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 256

// Function to calculate checksum using the Shannon method
unsigned long shannon_checksum(const char *buffer, size_t length) {
    unsigned long checksum = 0;
    int i;
    
    for (i = 0; i < length; i++) {
        checksum += buffer[i];
        checksum ^= (checksum << 3);
        checksum ^= (checksum >> 5);
    }
    
    return checksum;
}

// Function to read a file and return its contents
char* read_file(const char *filename, size_t *length) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Failed to open file");
        return NULL;
    }
    
    fseek(file, 0, SEEK_END);
    *length = ftell(file);
    fseek(file, 0, SEEK_SET);
    
    char *buffer = (char *)malloc(*length);
    if (!buffer) {
        perror("Failed to allocate memory");
        fclose(file);
        return NULL;
    }
    
    fread(buffer, 1, *length, file);
    fclose(file);
    return buffer;
}

// Function to calculate and display the checksum for a given filename
void calculate_and_display_checksum(const char *filename) {
    size_t length = 0;
    char *file_contents = read_file(filename, &length);
    
    if (!file_contents) {
        return;
    }
    
    unsigned long checksum = shannon_checksum(file_contents, length);
    printf("The Shannon checksum for file '%s' is: %lu\n", filename, checksum);
    
    free(file_contents);
}

// Main program entry point
int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename1> <filename2> ... <filenameN>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int i;
    for (i = 1; i < argc; i++) {
        calculate_and_display_checksum(argv[i]);
    }

    return EXIT_SUCCESS;
}