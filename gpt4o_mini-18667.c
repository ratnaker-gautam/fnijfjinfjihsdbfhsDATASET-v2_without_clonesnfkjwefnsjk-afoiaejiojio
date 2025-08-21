//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

// Define a structure to hold RGB and HEX values
typedef struct {
    unsigned char r, g, b; // RGB values
    char hex[7];           // HEX value as a string
} Color;

// Function to convert RGB to HEX
void* rgbToHex(void* arg) {
    Color* color = (Color*)arg;
    sprintf(color->hex, "#%02X%02X%02X", color->r, color->g, color->b);
    pthread_exit(NULL);
}

// Function to convert HEX to RGB
void* hexToRgb(void* arg) {
    Color* color = (Color*)arg;
    sscanf(color->hex, "#%02X%02X%02X", &color->r, &color->g, &color->b);
    pthread_exit(NULL);
}

// Function to create menu and handle user input
void displayMenu() {
    printf("Color Code Converter:\n");
    printf("1. Convert RGB to HEX\n");
    printf("2. Convert HEX to RGB\n");
    printf("3. Exit\n");
    printf("Choose an option: ");
}

// Function to handle the conversion process
void conversionProcess() {
    int option;
    pthread_t thread1, thread2;
    Color color;

    while (1) {
        displayMenu();
        scanf("%d", &option);
        
        if (option == 1) {
            printf("Enter RGB values (R G B): ");
            scanf("%hhu %hhu %hhu", &color.r, &color.g, &color.b);
            pthread_create(&thread1, NULL, rgbToHex, (void*)&color);
            pthread_join(thread1, NULL);
            printf("Converted HEX value: %s\n", color.hex);
        } else if (option == 2) {
            printf("Enter HEX value (e.g., #FF5733): ");
            scanf("%s", color.hex);
            pthread_create(&thread2, NULL, hexToRgb, (void*)&color);
            pthread_join(thread2, NULL);
            printf("Converted RGB values: (%d, %d, %d)\n", color.r, color.g, color.b);
        } else if (option == 3) {
            printf("Exiting...\n");
            break;
        } else {
            printf("Invalid option, please choose again.\n");
        }
    }
}

// Main function
int main() {
    printf("Welcome to the Color Code Converter!\n");
    conversionProcess();
    return 0;
}