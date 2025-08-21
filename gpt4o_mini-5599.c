//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define NUM_THREADS 3
#define SHAPE_SIZE 10

typedef struct {
    char shape[3]; // holds shape identifier
    int transformation; // holds the transformation state
} Shape;

void *draw_shape(void *arg) {
    Shape *s = (Shape *)arg;
    int i;

    while (1) {
        printf("\033[H\033[2J"); // Clear the console
        
        printf("Drawing shape: %s\n", s->shape);
        
        // Drawing the shape based on its type
        if (strcmp(s->shape, "O") == 0) { // Circle
            for (i = 0; i < SHAPE_SIZE; i++) {
                printf(" ");
            }
            printf("O\n");

        } else if (strcmp(s->shape, "[]") == 0) { // Square
            for (i = 0; i < SHAPE_SIZE; i++) {
                if (i == 0 || i == SHAPE_SIZE - 1) {
                    for (int j = 0; j < SHAPE_SIZE; j++) {
                        printf("[]");
                    }
                    printf("\n");
                } else {
                    for (int j = 0; j < SHAPE_SIZE; j++) {
                        printf("[] ");
                    }
                    printf("\n");
                }
            }

        } else if (strcmp(s->shape, "/\\") == 0) { // Triangle
            for (i = 0; i < SHAPE_SIZE; i++) {
                for (int j = 0; j < SHAPE_SIZE - i; j++) {
                    printf(" ");
                }
                for (int j = 0; j < (2 * i + 1); j++) {
                    printf("/");
                }
                printf("\n");
            }
        }

        // Handle transformation
        s->transformation = (s->transformation + 1) % 3; // Cycle through transformations
        
        // Switch shape type for the next transformation
        if (s->transformation == 0) {
            strcpy(s->shape, "O");
        } else if (s->transformation == 1) {
            strcpy(s->shape, "[]");
        } else {
            strcpy(s->shape, "/\\");
        }
        
        sleep(1); // Slow down the drawing for visibility
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    Shape shapes[NUM_THREADS];
    const char *shape_types[NUM_THREADS] = {"O", "[]", "/\\"};

    srand(time(NULL)); // Random seed for shape transformation

    // Initialize shapes
    for (int i = 0; i < NUM_THREADS; i++) {
        strcpy(shapes[i].shape, shape_types[i]);
        shapes[i].transformation = i; // Distinguish initial transformation state
        pthread_create(&threads[i], NULL, draw_shape, (void *)&shapes[i]);
    }

    // Join threads (though this will run indefinitely)
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}