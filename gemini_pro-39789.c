//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex to protect shared data
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Thread function to convert a color code to RGB values
void *convert_color_code(void *arg)
{
    // Get the color code from the argument
    char *color_code = (char *)arg;

    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Convert the color code to RGB values
    int r, g, b;
    sscanf(color_code, "#%02x%02x%02x", &r, &g, &b);

    // Print the RGB values
    printf("RGB values for %s: %d, %d, %d\n", color_code, r, g, b);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main()
{
    // Create an array of color codes
    char *color_codes[] = {
        "#FF0000", // Red
        "#00FF00", // Green
        "#0000FF", // Blue
        "#FFFF00", // Yellow
        "#00FFFF", // Cyan
        "#FF00FF", // Magenta
        "#FFFFFF", // White
        "#000000"  // Black
    };

    // Create an array of threads
    pthread_t threads[sizeof(color_codes) / sizeof(char *)];

    // Create a thread for each color code
    for (int i = 0; i < sizeof(color_codes) / sizeof(char *); i++)
    {
        pthread_create(&threads[i], NULL, convert_color_code, color_codes[i]);
    }

    // Join all the threads
    for (int i = 0; i < sizeof(color_codes) / sizeof(char *); i++)
    {
        pthread_join(threads[i], NULL);
    }

    // Destroy the mutex
    pthread_mutex_destroy(&mutex);

    return 0;
}