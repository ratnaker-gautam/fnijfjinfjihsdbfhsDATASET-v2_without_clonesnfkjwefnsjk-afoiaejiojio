//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the width and height of the image
#define WIDTH 800
#define HEIGHT 600

// Define the number of threads
#define NUM_THREADS 4

// Define the struct for passing data to threads
struct v {
    int x;
    int y;
    int value;
};

// Function to be executed by each thread
void *runner(void *param) {
    int x = ((struct v *) param)->x;
    int y = ((struct v *) param)->y;
    int value = ((struct v *) param)->value;

    // Set the pixel at (x, y) to the specified value
    for (int i = 0; i < value; i++) {
        printf("%c", 35);
    }
}

int main() {
    // Create an array to store the pixel values
    char pixels[WIDTH * HEIGHT];

    // Initialize the array with random values
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        pixels[i] = rand() % 36 + 33;
    }

    // Create an array of threads
    pthread_t threads[NUM_THREADS];

    // Create the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, runner, &(struct v){.x = i * WIDTH / NUM_THREADS,.y = 0,.value = 0});
    }

    // Wait for the threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the image
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", pixels[i * WIDTH + j]);
        }
        printf("\n");
    }

    return 0;
}