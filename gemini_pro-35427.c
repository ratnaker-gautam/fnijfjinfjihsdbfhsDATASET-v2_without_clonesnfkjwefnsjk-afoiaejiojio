//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Read an image file into a buffer
unsigned char *read_image(const char *filename, int *width, int *height) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        perror("fopen");
        return NULL;
    }

    // Read the BMP header
    unsigned char header[54];
    if (fread(header, 1, 54, fp) != 54) {
        perror("fread");
        fclose(fp);
        return NULL;
    }

    // Check the BMP header
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Invalid BMP header\n");
        fclose(fp);
        return NULL;
    }

    // Get the image width and height
    *width = *(int *)&header[18];
    *height = *(int *)&header[22];

    // Allocate a buffer for the image data
    unsigned char *data = malloc(*width * *height * 3);
    if (!data) {
        perror("malloc");
        fclose(fp);
        return NULL;
    }

    // Read the image data
    if (fread(data, 1, *width * *height * 3, fp) != *width * *height * 3) {
        perror("fread");
        fclose(fp);
        free(data);
        return NULL;
    }

    fclose(fp);
    return data;
}

// Write an image file from a buffer
int write_image(const char *filename, const unsigned char *data, int width, int height) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        perror("fopen");
        return -1;
    }

    // Write the BMP header
    unsigned char header[54] = {
        'B', 'M', 0, 0, 0, 0, 0, 0, 0, 0,
        54, 0, 0, 0, 40, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 1, 0, 24, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0
    };

    *(int *)&header[18] = width;
    *(int *)&header[22] = height;

    if (fwrite(header, 1, 54, fp) != 54) {
        perror("fwrite");
        fclose(fp);
        return -1;
    }

    // Write the image data
    if (fwrite(data, 1, width * height * 3, fp) != width * height * 3) {
        perror("fwrite");
        fclose(fp);
        return -1;
    }

    fclose(fp);
    return 0;
}

// Embed a watermark in an image
int embed_watermark(unsigned char *data, int width, int height, const char *watermark) {
    int watermark_length = strlen(watermark);

    // Embed the watermark length in the image
    data[0] = watermark_length;

    // Embed the watermark in the image
    for (int i = 0; i < watermark_length; i++) {
        data[i + 1] = watermark[i];
    }

    return 0;
}

// Extract a watermark from an image
char *extract_watermark(const unsigned char *data, int width, int height) {
    int watermark_length = data[0];

    // Allocate a buffer for the watermark
    char *watermark = malloc(watermark_length + 1);
    if (!watermark) {
        perror("malloc");
        return NULL;
    }

    // Extract the watermark from the image
    for (int i = 0; i < watermark_length; i++) {
        watermark[i] = data[i + 1];
    }

    watermark[watermark_length] = '\0';

    return watermark;
}

int main(int argc, char **argv) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <input image> <output image> <watermark>\n", argv[0]);
        return -1;
    }

    // Read the input image
    int width, height;
    unsigned char *data = read_image(argv[1], &width, &height);
    if (!data) {
        return -1;
    }

    // Embed the watermark in the image
    if (embed_watermark(data, width, height, argv[3]) != 0) {
        free(data);
        return -1;
    }

    // Write the output image
    if (write_image(argv[2], data, width, height) != 0) {
        free(data);
        return -1;
    }

    free(data);
    return 0;
}