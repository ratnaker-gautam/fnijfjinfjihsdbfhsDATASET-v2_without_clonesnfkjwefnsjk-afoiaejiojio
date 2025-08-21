//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

// Define the file name
#define FILE_NAME "the_infinite_canvas.txt"

// Define the file path
#define FILE_PATH "./files/"

// Structure to store the canvas data
typedef struct {
    int width;
    int height;
    char *data;
} canvas_t;

// Function to read the file
canvas_t *read_file(FILE *file) {
    // Check if the file exists
    if (file == NULL) {
        perror("File not found");
        return NULL;
    }

    // Get the file size
    long file_size = ftell(file);
    if (file_size < 0) {
        perror("Error reading file size");
        return NULL;
    }

    // Allocate memory for the canvas data
    canvas_t *canvas = (canvas_t *)calloc(1, sizeof(canvas_t));
    if (canvas == NULL) {
        perror("Memory allocation failed");
        return NULL;
    }

    // Read the file data
    char buffer[1024];
    int bytes_read = fread(buffer, 1, 1024, file);
    while (bytes_read > 0) {
        // Add the data to the canvas
        canvas->data = realloc(canvas->data, (canvas->width * canvas->height) * sizeof(char));
        if (canvas->data == NULL) {
            perror("Memory allocation failed");
            return NULL;
        }
        memcpy(canvas->data, buffer, bytes_read);
        canvas->width = (canvas->width * canvas->height) / bytes_read;
        canvas->height = bytes_read / canvas->width;
        bytes_read = fread(buffer, 1, 1024, file);
    }

    // Close the file
    fclose(file);

    return canvas;
}

// Function to write the file
void write_file(canvas_t *canvas) {
    // Check if the file exists
    if (canvas == NULL) {
        perror("Canvas not found");
        return;
    }

    // Open the file
    FILE *file = fopen(FILE_PATH FILE_NAME, "w");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    // Write the canvas data
    int bytes_written = 0;
    for (int i = 0; i < canvas->height; i++) {
        for (int j = 0; j < canvas->width; j++) {
            char pixel = canvas->data[i * canvas->width + j];
            fwrite(&pixel, 1, 1, file);
            bytes_written++;
        }
    }

    // Close the file
    fclose(file);
}

int main() {
    // Create a canvas
    canvas_t *canvas = read_file(NULL);
    if (canvas == NULL) {
        perror("Error reading file");
        return 1;
    }

    // Draw some shapes
    for (int i = 0; i < 100; i++) {
        // Get a random coordinate
        int x = rand() % canvas->width;
        int y = rand() % canvas->height;

        // Draw a shape
        switch (rand() % 3) {
            case 0:
                // Draw a circle
                canvas->data[y * canvas->width + x] = '#';
                break;
            case 1:
                // Draw a square
                canvas->data[y * canvas->width + x] = 'O';
                break;
            case 2:
                // Draw a line
                canvas->data[y * canvas->width + x] = 'I';
                break;
        }
    }

    // Write the file
    write_file(canvas);

    return 0;
}