//Falcon-180B DATASET v1.0 Category: Image Editor ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 640
#define HEIGHT 480
#define MAX_PIXELS (WIDTH * HEIGHT)

typedef struct {
    int x, y;
    int r, g, b;
} Pixel;

int main() {
    srand(time(0));

    Pixel *image = (Pixel*)malloc(MAX_PIXELS * sizeof(Pixel));
    if (!image) {
        printf("Error: Failed to allocate memory for image.\n");
        return 1;
    }

    for (int i = 0; i < MAX_PIXELS; i++) {
        image[i].x = i % WIDTH;
        image[i].y = i / WIDTH;
        image[i].r = rand() % 256;
        image[i].g = rand() % 256;
        image[i].b = rand() % 256;
    }

    printf("Press any key to start editing...\n");
    getchar();

    while (1) {
        char command;
        scanf("%c", &command);

        switch (command) {
            case 'q':
                printf("Quitting...\n");
                free(image);
                return 0;

            case 'c':
                printf("Clearing image...\n");
                for (int i = 0; i < MAX_PIXELS; i++) {
                    image[i].r = 0;
                    image[i].g = 0;
                    image[i].b = 0;
                }
                break;

            case's':
                printf("Saving image...\n");
                // TODO: Save image to file
                break;

            case 'h':
                printf("Help:\n");
                printf("q - Quit\n");
                printf("c - Clear\n");
                printf("s - Save\n");
                printf("h - Help\n");
                break;

            default:
                printf("Invalid command.\n");
        }
    }

    free(image);
    return 0;
}