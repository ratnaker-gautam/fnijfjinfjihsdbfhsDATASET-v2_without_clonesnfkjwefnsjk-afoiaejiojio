//Falcon-180B DATASET v1.0 Category: Image Editor ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 1000
#define MAX_HEIGHT 1000

typedef struct {
    int width;
    int height;
    char *data;
} Image;

Image *create_image(int width, int height) {
    Image *image = (Image *)malloc(sizeof(Image));
    image->width = width;
    image->height = height;
    image->data = (char *)malloc(sizeof(char) * width * height * 3); // RGB
    return image;
}

void destroy_image(Image *image) {
    free(image->data);
    free(image);
}

void set_pixel(Image *image, int x, int y, int r, int g, int b) {
    int offset = (y * image->width + x) * 3;
    image->data[offset] = r;
    image->data[offset + 1] = g;
    image->data[offset + 2] = b;
}

void save_image(const char *filename, Image *image) {
    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", filename);
        exit(1);
    }

    fprintf(file, "P6\n%d %d\n255\n", image->width, image->height);
    fwrite(image->data, sizeof(char), image->width * image->height * 3, file);

    fclose(file);
}

int main() {
    Image *image = create_image(MAX_WIDTH, MAX_HEIGHT);

    // Example code to draw a red circle in the center of the image
    int center_x = image->width / 2;
    int center_y = image->height / 2;
    int radius = (image->width / 2) - 10;
    for (int x = center_x - radius; x <= center_x + radius; x++) {
        for (int y = center_y - radius; y <= center_y + radius; y++) {
            int distance = sqrt(pow(x - center_x, 2) + pow(y - center_y, 2));
            if (distance <= radius) {
                set_pixel(image, x, y, 255, 0, 0);
            }
        }
    }

    save_image("circle.png", image);

    destroy_image(image);

    return 0;
}