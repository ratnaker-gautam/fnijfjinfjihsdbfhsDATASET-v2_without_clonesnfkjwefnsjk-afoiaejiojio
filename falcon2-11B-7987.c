//Falcon2-11B DATASET v1.0 Category: Image Editor ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int width;
    int height;
    int channels;
    unsigned char* data;
} Image;

void resize_image(Image* image, int new_width, int new_height) {
    int width_diff = new_width - image->width;
    int height_diff = new_height - image->height;
    int channel_diff = image->channels;

    int new_data_size = width_diff * height_diff * channel_diff;
    if (new_data_size == 0) {
        return; // No data to resize
    }

    unsigned char* new_data = (unsigned char*) malloc(new_data_size);
    if (new_data == NULL) {
        fprintf(stderr, "Error: Failed to allocate memory for new data.\n");
        return;
    }

    for (int i = 0; i < width_diff; i++) {
        for (int j = 0; j < height_diff; j++) {
            for (int k = 0; k < channel_diff; k++) {
                new_data[i * height_diff * channel_diff + j * channel_diff + k] =
                    image->data[i * image->height * image->channels + j * image->channels + k];
            }
        }
    }

    free(image->data);
    image->data = new_data;
    image->width = new_width;
    image->height = new_height;
    image->channels = channel_diff;
}

int main() {
    Image image;
    image.width = 512;
    image.height = 512;
    image.channels = 3;
    image.data = (unsigned char*) malloc(image.width * image.height * image.channels);
    if (image.data == NULL) {
        fprintf(stderr, "Error: Failed to allocate memory for image data.\n");
        return 1;
    }

    for (int i = 0; i < image.width * image.height * image.channels; i++) {
        image.data[i] = i % 256;
    }

    int new_width = 256;
    int new_height = 256;
    resize_image(&image, new_width, new_height);

    for (int i = 0; i < image.width * image.height * image.channels; i++) {
        printf("%02x ", image.data[i]);
    }
    printf("\n");

    return 0;
}