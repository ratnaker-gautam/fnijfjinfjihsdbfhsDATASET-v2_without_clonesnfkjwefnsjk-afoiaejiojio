//GEMINI-pro DATASET v1.0 Category: Text to ASCII art generator ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_THREADS 8

// ASCII character set
char *charset = " .,-~:;=@#";

// Image dimensions
int width, height;

// Input text
char *text;

// Output image
unsigned char *image;

// Thread data
typedef struct {
    int start;
    int end;
} thread_data;

// Thread function
void *thread_func(void *arg) {
    thread_data *data = (thread_data *)arg;

    // Convert the text to ASCII art in the specified range
    for (int i = data->start; i < data->end; i++) {
        char c = text[i];
        int index = (int)((float)c / 255 * (strlen(charset) - 1));
        image[i] = charset[index];
    }

    return NULL;
}

// Create and start threads
void create_threads(int num_threads) {
    pthread_t threads[MAX_THREADS];
    thread_data data[MAX_THREADS];

    // Divide the work among the threads
    int chunk_size = width / num_threads;
    for (int i = 0; i < num_threads; i++) {
        data[i].start = i * chunk_size;
        data[i].end = (i + 1) * chunk_size;
        if (i == num_threads - 1) {
            data[i].end = width;
        }

        // Create the thread
        pthread_create(&threads[i], NULL, thread_func, &data[i]);
    }

    // Join the threads
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }
}

// Generate the ASCII art image
void generate_image(char *text, int width, int height) {
    // Allocate memory for the image
    image = malloc(width * height);

    // Create threads to convert the text to ASCII art
    int num_threads = 4;
    create_threads(num_threads);

    // Print the ASCII art image
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%c", image[i * width + j]);
        }
        printf("\n");
    }

    // Free the memory allocated for the image
    free(image);
}

// Get the dimensions of the text
void get_text_dimensions(char *text, int *width, int *height) {
    int max_width = 0;
    int max_height = 0;

    // Iterate over the lines of text
    char *line = strtok(text, "\n");
    while (line != NULL) {
        // Get the width of the line
        int line_width = strlen(line);
        if (line_width > max_width) {
            max_width = line_width;
        }

        // Get the number of lines
        max_height++;

        // Get the next line
        line = strtok(NULL, "\n");
    }

    // Set the output parameters
    *width = max_width;
    *height = max_height;
}

// Main function
int main() {
    // Get the input text
    text = "Hello, world!";

    // Get the dimensions of the text
    get_text_dimensions(text, &width, &height);

    // Generate the ASCII art image
    generate_image(text, width, height);

    return 0;
}