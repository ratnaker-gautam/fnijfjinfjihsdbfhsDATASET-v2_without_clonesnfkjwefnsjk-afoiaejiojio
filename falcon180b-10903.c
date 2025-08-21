//Falcon-180B DATASET v1.0 Category: Memory management ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000 // Maximum size of the buffer

char* buffer = NULL; // Pointer to the buffer
int buffer_size = 0; // Current size of the buffer

// Function to initialize the buffer
void init_buffer() {
    buffer = (char*) malloc(MAX_SIZE);
    if (buffer == NULL) {
        printf("Error: Failed to allocate memory for buffer.\n");
        exit(1);
    }
    buffer_size = 0;
}

// Function to append a string to the buffer
void append_string(char* str) {
    int len = strlen(str);
    if (buffer_size + len >= MAX_SIZE) {
        printf("Error: Buffer is full.\n");
        exit(1);
    }
    strcat(buffer, str);
    buffer_size += len;
}

// Function to clear the buffer
void clear_buffer() {
    buffer_size = 0;
    strcpy(buffer, "");
}

// Function to print the buffer
void print_buffer() {
    printf("Buffer:\n%s\n", buffer);
}

int main() {
    init_buffer(); // Initialize the buffer

    append_string("Hello, world!");
    append_string(" This is a test.");
    print_buffer();

    clear_buffer(); // Clear the buffer

    append_string("The buffer is now empty.");
    print_buffer();

    free(buffer); // Free the memory allocated for the buffer
    return 0;
}