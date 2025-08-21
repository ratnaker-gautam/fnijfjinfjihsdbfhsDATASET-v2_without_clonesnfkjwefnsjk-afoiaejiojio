//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <errno.h>

#define HEX_COLOR_LENGTH 7
#define RGB_COLOR_LENGTH 16

// Structure to hold color information
typedef struct {
    char hex[HEX_COLOR_LENGTH];
    int r;
    int g;
    int b;
} Color;

void* hex_to_rgb(void* arg) {
    Color* color = (Color*) arg;

    // Convert hexadecimal to decimal RGB values
    if (sscanf(color->hex + 1, "%02x%02x%02x", &color->r, &color->g, &color->b) != 3) {
        fprintf(stderr, "Error: Invalid hex color format.\n");
        pthread_exit((void*) -1);
    }

    return NULL;
}

void* rgb_to_hex(void* arg) {
    Color* color = (Color*) arg;

    // Create the hexadecimal string
    snprintf(color->hex, HEX_COLOR_LENGTH, "#%02x%02x%02x", color->r, color->g, color->b);
    
    return NULL;
}

void print_color(Color* color) {
    printf("Hex: %s | RGB: (%d, %d, %d)\n", color->hex, color->r, color->g, color->b);
}

int main() {
    Color color;

    // User input for hexadecimal color
    printf("Enter a hex color code (e.g. #ff5733): ");
    scanf("%6s", color.hex);

    pthread_t thread1, thread2;

    // Create a thread to convert hex to RGB
    if (pthread_create(&thread1, NULL, hex_to_rgb, (void*)&color) != 0) {
        fprintf(stderr, "Error: Unable to create thread for hex to RGB conversion. %s\n", strerror(errno));
        return EXIT_FAILURE;
    }

    // Wait for the hex to RGB thread to finish
    pthread_join(thread1, NULL);
    
    // Print the RGB values
    print_color(&color);

    // Create a thread to convert RGB back to hex
    if (pthread_create(&thread2, NULL, rgb_to_hex, (void*)&color) != 0) {
        fprintf(stderr, "Error: Unable to create thread for RGB to hex conversion. %s\n", strerror(errno));
        return EXIT_FAILURE;
    }

    // Wait for the RGB to hex thread to finish
    pthread_join(thread2, NULL);

    // Print the hex value converted back from RGB
    print_color(&color);

    return EXIT_SUCCESS;
}