//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

typedef struct {
    uint32_t width, height;
    uint8_t *data;
} Image;

Image *image_new(uint32_t width, uint32_t height) {
    Image *image = malloc(sizeof(Image));
    if (!image) {
        perror("malloc");
        return NULL;
    }
    image->width = width;
    image->height = height;
    image->data = malloc(width * height * sizeof(uint8_t));
    if (!image->data) {
        perror("malloc");
        free(image);
        return NULL;
    }
    return image;
}

void image_free(Image *image) {
    free(image->data);
    free(image);
}

int image_load(Image *image, const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("fopen");
        return -1;
    }
    if (fread(&image->width, sizeof(uint32_t), 1, file) != 1) {
        perror("fread");
        fclose(file);
        return -1;
    }
    if (fread(&image->height, sizeof(uint32_t), 1, file) != 1) {
        perror("fread");
        fclose(file);
        return -1;
    }
    if (fread(image->data, sizeof(uint8_t), image->width * image->height, file) != image->width * image->height) {
        perror("fread");
        fclose(file);
        return -1;
    }
    fclose(file);
    return 0;
}

int image_save(Image *image, const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        perror("fopen");
        return -1;
    }
    if (fwrite(&image->width, sizeof(uint32_t), 1, file) != 1) {
        perror("fwrite");
        fclose(file);
        return -1;
    }
    if (fwrite(&image->height, sizeof(uint32_t), 1, file) != 1) {
        perror("fwrite");
        fclose(file);
        return -1;
    }
    if (fwrite(image->data, sizeof(uint8_t), image->width * image->height, file) != image->width * image->height) {
        perror("fwrite");
        fclose(file);
        return -1;
    }
    fclose(file);
    return 0;
}

void image_flip_horizontal(Image *image) {
    for (uint32_t y = 0; y < image->height; y++) {
        for (uint32_t x = 0; x < image->width / 2; x++) {
            uint8_t temp = image->data[y * image->width + x];
            image->data[y * image->width + x] = image->data[y * image->width + image->width - x - 1];
            image->data[y * image->width + image->width - x - 1] = temp;
        }
    }
}

void image_flip_vertical(Image *image) {
    for (uint32_t y = 0; y < image->height / 2; y++) {
        for (uint32_t x = 0; x < image->width; x++) {
            uint8_t temp = image->data[y * image->width + x];
            image->data[y * image->width + x] = image->data[(image->height - y - 1) * image->width + x];
            image->data[(image->height - y - 1) * image->width + x] = temp;
        }
    }
}

void image_brightness_contrast(Image *image, double brightness, double contrast) {
    for (uint32_t y = 0; y < image->height; y++) {
        for (uint32_t x = 0; x < image->width; x++) {
            double value = image->data[y * image->width + x];
            value += brightness;
            value *= contrast;
            value = fmax(0, fmin(255, value));
            image->data[y * image->width + x] = (uint8_t)value;
        }
    }
}

int main(int argc, char **argv) {
    if (argc != 5) {
        fprintf(stderr, "Usage: %s <input> <output> <task> <args>\n", argv[0]);
        return -1;
    }
    const char *input_filename = argv[1];
    const char *output_filename = argv[2];
    const char *task = argv[3];
    const char *args = argv[4];

    Image *image = image_new(0, 0);
    if (!image) {
        return -1;
    }
    if (image_load(image, input_filename) != 0) {
        image_free(image);
        return -1;
    }

    if (strcmp(task, "flip_horizontal") == 0) {
        image_flip_horizontal(image);
    } else if (strcmp(task, "flip_vertical") == 0) {
        image_flip_vertical(image);
    } else if (strcmp(task, "brightness_contrast") == 0) {
        double brightness = atof(args);
        double contrast = atof(args + strlen(args) / 2 + 1);
        image_brightness_contrast(image, brightness, contrast);
    } else {
        fprintf(stderr, "Invalid task: %s\n", task);
        image_free(image);
        return -1;
    }

    if (image_save(image, output_filename) != 0) {
        image_free(image);
        return -1;
    }

    image_free(image);
    return 0;
}