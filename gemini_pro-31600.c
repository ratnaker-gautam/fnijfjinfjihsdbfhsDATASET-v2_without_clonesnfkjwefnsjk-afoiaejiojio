//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_WIDTH 800
#define MAX_HEIGHT 600

typedef struct {
    unsigned char *data;
    int width;
    int height;
} Image;

Image *read_image(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        return NULL;
    }

    unsigned char header[18];
    if (fread(header, sizeof(header), 1, fp) != 1) {
        fclose(fp);
        return NULL;
    }

    if (memcmp(header, "BM", 2) != 0) {
        fclose(fp);
        return NULL;
    }

    int width = *(int *)&header[18];
    int height = *(int *)&header[22];

    Image *image = malloc(sizeof(Image));
    image->width = width;
    image->height = height;
    image->data = malloc(width * height * 3);

    if (fread(image->data, width * height * 3, 1, fp) != 1) {
        fclose(fp);
        free(image->data);
        free(image);
        return NULL;
    }

    fclose(fp);

    return image;
}

void write_image(const char *filename, Image *image) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        return;
    }

    unsigned char header[18] = {
        'B', 'M',
        0, 0, 0, 0,
        0, 0, 0, 0,
        54, 0, 0, 0,
        40, 0, 0, 0,
        0, 0, 0, 0,
        0, 0, 0, 0,
        1, 0, 24, 0
    };

    *(int *)&header[2] = image->width * image->height * 3 + 54;
    *(int *)&header[18] = image->width;
    *(int *)&header[22] = image->height;

    fwrite(header, sizeof(header), 1, fp);
    fwrite(image->data, image->width * image->height * 3, 1, fp);

    fclose(fp);
}

void blur_image(Image *image) {
    unsigned char *blurred_data = malloc(image->width * image->height * 3);
    if (blurred_data == NULL) {
        return;
    }

    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            int sum[3] = {0, 0, 0};
            int count = 0;

            for (int dy = -1; dy <= 1; dy++) {
                for (int dx = -1; dx <= 1; dx++) {
                    int sx = x + dx;
                    int sy = y + dy;

                    if (sx >= 0 && sx < image->width && sy >= 0 && sy < image->height) {
                        sum[0] += image->data[(sy * image->width + sx) * 3 + 0];
                        sum[1] += image->data[(sy * image->width + sx) * 3 + 1];
                        sum[2] += image->data[(sy * image->width + sx) * 3 + 2];
                        count++;
                    }
                }
            }

            blurred_data[(y * image->width + x) * 3 + 0] = sum[0] / count;
            blurred_data[(y * image->width + x) * 3 + 1] = sum[1] / count;
            blurred_data[(y * image->width + x) * 3 + 2] = sum[2] / count;
        }
    }

    free(image->data);
    image->data = blurred_data;
}

void brighten_image(Image *image, int amount) {
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            for (int c = 0; c < 3; c++) {
                int value = image->data[(y * image->width + x) * 3 + c] + amount;
                if (value < 0) {
                    value = 0;
                } else if (value > 255) {
                    value = 255;
                }
                image->data[(y * image->width + x) * 3 + c] = value;
            }
        }
    }
}

void contrast_image(Image *image, int amount) {
    float factor = (259.0 - amount) / 255.0;

    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            for (int c = 0; c < 3; c++) {
                float value = image->data[(y * image->width + x) * 3 + c] * factor;
                if (value < 0) {
                    value = 0;
                } else if (value > 255) {
                    value = 255;
                }
                image->data[(y * image->width + x) * 3 + c] = value;
            }
        }
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <input_file> [<output_file>] [<operation> [<amount>]]\n", argv[0]);
        return 1;
    }

    Image *image = read_image(argv[1]);
    if (image == NULL) {
        printf("Error: could not read image '%s'\n", argv[1]);
        return 1;
    }

    if (argc >= 3) {
        if (strcmp(argv[2], "blur") == 0) {
            blur_image(image);
        } else if (strcmp(argv[2], "brighten") == 0) {
            if (argc >= 4) {
                int amount = atoi(argv[3]);
                brighten_image(image, amount);
            } else {
                printf("Error: missing amount for 'brighten' operation\n");
                return 1;
            }
        } else if (strcmp(argv[2], "contrast") == 0) {
            if (argc >= 4) {
                int amount = atoi(argv[3]);
                contrast_image(image, amount);
            } else {
                printf("Error: missing amount for 'contrast' operation\n");
                return 1;
            }
        } else {
            printf("Error: unknown operation '%s'\n", argv[2]);
            return 1;
        }
    }

    const char *output_file = "output.bmp";
    if (argc >= 4) {
        output_file = argv[3];
    }

    write_image(output_file, image);

    free(image->data);
    free(image);

    printf("Image '%s' edited and saved to '%s'\n", argv[1], output_file);

    return 0;
}