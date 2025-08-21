//GEMINI-pro DATASET v1.0 Category: Text to ASCII art generator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <pthread.h>
#include <unistd.h>

#define ASCII_WIDTH 80
#define ASCII_HEIGHT 24

struct pixel {
    int x;
    int y;
    char c;
};

struct thread_data {
    pthread_t thread_id;
    int start_row;
    int end_row;
    struct pixel *pixels;
    int pixels_count;
};

void *thread_function(void *arg) {
    struct thread_data *data = (struct thread_data *)arg;

    for (int i = data->start_row; i < data->end_row; i++) {
        for (int j = 0; j < ASCII_WIDTH; j++) {
            int index = (i * ASCII_WIDTH) + j;
            if (index < data->pixels_count) {
                printf("%c", data->pixels[index].c);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return NULL;
}

int main() {
    char *text = "Hello, world!";
    int text_length = strlen(text);

    // Calculate the size of the ASCII art
    int ascii_width = ASCII_WIDTH;
    int ascii_height = ceil((float)text_length / ASCII_WIDTH);

    // Create the pixels array
    struct pixel pixels[ASCII_WIDTH * ASCII_HEIGHT];
    int pixels_count = 0;

    // Convert the text to ASCII art
    for (int i = 0; i < text_length; i++) {
        char c = text[i];
        int x = i % ASCII_WIDTH;
        int y = i / ASCII_WIDTH;

        struct pixel pixel = {
            .x = x,
            .y = y,
            .c = c
        };

        pixels[pixels_count++] = pixel;
    }

    // Create the thread data
    struct thread_data thread_data[4];
    for (int i = 0; i < 4; i++) {
        thread_data[i].start_row = i * (ASCII_HEIGHT / 4);
        thread_data[i].end_row = (i + 1) * (ASCII_HEIGHT / 4);
        thread_data[i].pixels = pixels;
        thread_data[i].pixels_count = pixels_count;
    }

    // Create the threads
    for (int i = 0; i < 4; i++) {
        pthread_create(&thread_data[i].thread_id, NULL, thread_function, &thread_data[i]);
    }

    // Wait for the threads to finish
    for (int i = 0; i < 4; i++) {
        pthread_join(thread_data[i].thread_id, NULL);
    }

    return 0;
}