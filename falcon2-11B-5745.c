//Falcon2-11B DATASET v1.0 Category: Browser Plugin ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

struct Image {
    int width;
    int height;
    int data[100][100];
};

int get_zoom_factor(struct Image *image, int mouse_x, int mouse_y) {
    int zoom_factor = 1;
    int width = image->width;
    int height = image->height;
    int x_offset = mouse_x - (width / 2);
    int y_offset = mouse_y - (height / 2);

    if (x_offset < 0) {
        zoom_factor = 2;
    } else if (x_offset >= width) {
        zoom_factor = -2;
    }

    if (y_offset < 0) {
        zoom_factor = -2;
    } else if (y_offset >= height) {
        zoom_factor = 2;
    }

    return zoom_factor;
}

void zoom_image(struct Image *image, int zoom_factor) {
    int width = image->width;
    int height = image->height;

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            image->data[y][x] = image->data[y * zoom_factor][x * zoom_factor];
        }
    }
}

int main() {
    struct Image image = {100, 100, {0}};

    printf("Original Image: \n");
    for (int y = 0; y < image.height; y++) {
        for (int x = 0; x < image.width; x++) {
            printf("%3d", image.data[y][x]);
        }
        printf("\n");
    }

    int mouse_x = 50;
    int mouse_y = 50;

    while (1) {
        int zoom_factor = get_zoom_factor(&image, mouse_x, mouse_y);
        printf("Zoom Factor: %d\n", zoom_factor);
        zoom_image(&image, zoom_factor);

        printf("Zoomed Image: \n");
        for (int y = 0; y < image.height; y++) {
            for (int x = 0; x < image.width; x++) {
                printf("%3d", image.data[y][x]);
            }
            printf("\n");
        }

        int key = getchar();
        if (key == 'q') {
            break;
        }
    }

    return 0;
}