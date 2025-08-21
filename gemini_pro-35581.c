//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: creative
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    unsigned char *data;
    int width;
    int height;
} Image;

Image *read_image(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        return NULL;
    }

    Image *image = malloc(sizeof(Image));
    if (image == NULL) {
        fprintf(stderr, "Error: could not allocate memory for image\n");
        fclose(fp);
        return NULL;
    }

    // Read the header
    unsigned char header[14];
    if (fread(header, 1, 14, fp) != 14) {
        fprintf(stderr, "Error: could not read header from file %s\n", filename);
        fclose(fp);
        free(image);
        return NULL;
    }

    // Check the header
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: file %s is not a valid BMP file\n", filename);
        fclose(fp);
        free(image);
        return NULL;
    }

    // Read the dimensions
    image->width = header[18] | (header[19] << 8);
    image->height = header[22] | (header[23] << 8);

    // Read the data
    image->data = malloc(image->width * image->height * 3);
    if (image->data == NULL) {
        fprintf(stderr, "Error: could not allocate memory for image data\n");
        fclose(fp);
        free(image);
        return NULL;
    }

    if (fread(image->data, 1, image->width * image->height * 3, fp) != image->width * image->height * 3) {
        fprintf(stderr, "Error: could not read image data from file %s\n", filename);
        fclose(fp);
        free(image->data);
        free(image);
        return NULL;
    }

    fclose(fp);

    return image;
}

void write_image(const Image *image, const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        return;
    }

    // Write the header
    unsigned char header[14] = {'B', 'M', 0, 0, 0, 0, 0, 0, 0, 0, 54, 0, 0, 0};
    header[2] = (image->width & 0xFF);
    header[3] = (image->width >> 8);
    header[4] = (image->height & 0xFF);
    header[5] = (image->height >> 8);
    if (fwrite(header, 1, 14, fp) != 14) {
        fprintf(stderr, "Error: could not write header to file %s\n", filename);
        fclose(fp);
        return;
    }

    // Write the data
    if (fwrite(image->data, 1, image->width * image->height * 3, fp) != image->width * image->height * 3) {
        fprintf(stderr, "Error: could not write image data to file %s\n", filename);
        fclose(fp);
        return;
    }

    fclose(fp);
}

void embed_watermark(Image *image, const char *watermark) {
    int i, j, k;
    int watermark_length = strlen(watermark);

    for (i = 0; i < image->height; i++) {
        for (j = 0; j < image->width; j++) {
            for (k = 0; k < 3; k++) {
                // Embed the watermark in the least significant bit of each pixel
                image->data[i * image->width * 3 + j * 3 + k] &= ~1;
                image->data[i * image->width * 3 + j * 3 + k] |= (watermark[i % watermark_length] & 1);
            }
        }
    }
}

char *extract_watermark(const Image *image) {
    int i, j, k;
    int watermark_length = 0;

    // Find the length of the watermark
    for (i = 0; i < image->height; i++) {
        for (j = 0; j < image->width; j++) {
            for (k = 0; k < 3; k++) {
                watermark_length += (image->data[i * image->width * 3 + j * 3 + k] & 1);
            }
        }
    }

    // Extract the watermark
    char *watermark = malloc(watermark_length + 1);
    if (watermark == NULL) {
        fprintf(stderr, "Error: could not allocate memory for watermark\n");
        return NULL;
    }

    int watermark_index = 0;
    for (i = 0; i < image->height; i++) {
        for (j = 0; j < image->width; j++) {
            for (k = 0; k < 3; k++) {
                watermark[watermark_index++] = (image->data[i * image->width * 3 + j * 3 + k] & 1) + '0';
            }
        }
    }

    watermark[watermark_length] = '\0';

    return watermark;
}

int main(int argc, char **argv) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <input_image> <watermark> <output_image>\n", argv[0]);
        return 1;
    }

    Image *image = read_image(argv[1]);
    if (image == NULL) {
        return 1;
    }

    embed_watermark(image, argv[2]);

    write_image(image, argv[3]);

    free(image->data);
    free(image);

    return 0;
}