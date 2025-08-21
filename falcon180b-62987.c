//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a line of text
#define MAX_LINE_LENGTH 1024

// Define the maximum number of lines that can be stored in the buffer
#define MAX_NUM_LINES 1000

// Define the size of the buffer
#define BUFFER_SIZE (MAX_NUM_LINES * MAX_LINE_LENGTH)

// Define the structure for the line of text
typedef struct {
    char text[MAX_LINE_LENGTH];
    int length;
} Line;

// Define the structure for the buffer
typedef struct {
    Line lines[MAX_NUM_LINES];
    int num_lines;
} Buffer;

// Function to initialize the buffer
void init_buffer(Buffer *buffer) {
    buffer->num_lines = 0;
}

// Function to add a line of text to the buffer
void add_line(Buffer *buffer, char *text) {
    if (buffer->num_lines >= MAX_NUM_LINES) {
        printf("Error: Buffer is full.\n");
        return;
    }

    Line *line = &buffer->lines[buffer->num_lines];
    strcpy(line->text, text);
    line->length = strlen(text);

    buffer->num_lines++;
}

// Function to display the buffer
void display_buffer(Buffer *buffer) {
    printf("Buffer:\n");

    for (int i = 0; i < buffer->num_lines; i++) {
        printf("%d: %s\n", i+1, buffer->lines[i].text);
    }
}

// Function to clear the buffer
void clear_buffer(Buffer *buffer) {
    buffer->num_lines = 0;
}

// Main function
int main() {
    Buffer buffer;
    init_buffer(&buffer);

    char text[MAX_LINE_LENGTH];

    while (fgets(text, MAX_LINE_LENGTH, stdin)!= NULL) {
        add_line(&buffer, text);
    }

    display_buffer(&buffer);

    clear_buffer(&buffer);

    return 0;
}