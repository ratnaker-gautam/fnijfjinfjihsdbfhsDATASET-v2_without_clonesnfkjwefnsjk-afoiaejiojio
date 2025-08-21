//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_IMAGE_SIZE 1024 * 1024

typedef struct {
    unsigned char *data;
    int width;
    int height;
} Image;

Image *load_image(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        return NULL;
    }

    Image *image = malloc(sizeof(Image));
    if (!image) {
        fprintf(stderr, "Error: could not allocate memory for image\n");
        fclose(fp);
        return NULL;
    }

    fseek(fp, 0, SEEK_END);
    long file_size = ftell(fp);
    rewind(fp);

    image->data = malloc(file_size);
    if (!image->data) {
        fprintf(stderr, "Error: could not allocate memory for image data\n");
        fclose(fp);
        free(image);
        return NULL;
    }

    fread(image->data, 1, file_size, fp);
    fclose(fp);

    image->width = 0;
    image->height = 0;

    return image;
}

void free_image(Image *image) {
    free(image->data);
    free(image);
}

int encode_watermark(Image *image, const char *watermark) {
    if (strlen(watermark) > MAX_IMAGE_SIZE) {
        fprintf(stderr, "Error: watermark too long\n");
        return -1;
    }

    for (int i = 0; i < strlen(watermark); i++) {
        image->data[i] ^= watermark[i];
    }

    return 0;
}

int decode_watermark(Image *image) {
    char watermark[MAX_IMAGE_SIZE + 1];
    memset(watermark, 0, MAX_IMAGE_SIZE + 1);

    for (int i = 0; i < strlen(watermark); i++) {
        watermark[i] ^= image->data[i];
    }

    printf("Watermark: %s\n", watermark);

    return 0;
}

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input image> <watermark>\n", argv[0]);
        return 1;
    }

    Image *image = load_image(argv[1]);
    if (!image) {
        return 1;
    }

    int result = encode_watermark(image, argv[2]);
    if (result != 0) {
        free_image(image);
        return 1;
    }

    decode_watermark(image);

    free_image(image);

    return 0;
}