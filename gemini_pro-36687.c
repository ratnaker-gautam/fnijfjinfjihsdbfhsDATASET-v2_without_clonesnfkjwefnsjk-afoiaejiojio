//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

struct image {
    int width, height;
    double complex *data;
};

struct watermark {
    int width, height;
    double complex *data;
};

struct image *read_image(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("fopen");
        return NULL;
    }

    int width, height;
    if (fscanf(fp, "%d %d\n", &width, &height) != 2) {
        perror("fscanf");
        fclose(fp);
        return NULL;
    }

    struct image *image = malloc(sizeof(struct image));
    image->width = width;
    image->height = height;
    image->data = malloc(width * height * sizeof(double complex));

    for (int i = 0; i < width * height; i++) {
        double real, imag;
        if (fscanf(fp, "%lf %lf\n", &real, &imag) != 2) {
            perror("fscanf");
            fclose(fp);
            free(image->data);
            free(image);
            return NULL;
        }
        image->data[i] = real + imag * I;
    }

    fclose(fp);
    return image;
}

void write_image(const char *filename, const struct image *image) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        perror("fopen");
        return;
    }

    fprintf(fp, "%d %d\n", image->width, image->height);

    for (int i = 0; i < image->width * image->height; i++) {
        fprintf(fp, "%.15lf %.15lf\n", creal(image->data[i]), cimag(image->data[i]));
    }

    fclose(fp);
}

struct watermark *read_watermark(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("fopen");
        return NULL;
    }

    int width, height;
    if (fscanf(fp, "%d %d\n", &width, &height) != 2) {
        perror("fscanf");
        fclose(fp);
        return NULL;
    }

    struct watermark *watermark = malloc(sizeof(struct watermark));
    watermark->width = width;
    watermark->height = height;
    watermark->data = malloc(width * height * sizeof(double complex));

    for (int i = 0; i < width * height; i++) {
        double real, imag;
        if (fscanf(fp, "%lf %lf\n", &real, &imag) != 2) {
            perror("fscanf");
            fclose(fp);
            free(watermark->data);
            free(watermark);
            return NULL;
        }
        watermark->data[i] = real + imag * I;
    }

    fclose(fp);
    return watermark;
}

void write_watermark(const char *filename, const struct watermark *watermark) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        perror("fopen");
        return;
    }

    fprintf(fp, "%d %d\n", watermark->width, watermark->height);

    for (int i = 0; i < watermark->width * watermark->height; i++) {
        fprintf(fp, "%.15lf %.15lf\n", creal(watermark->data[i]), cimag(watermark->data[i]));
    }

    fclose(fp);
}

struct image *embed_watermark(const struct image *image, const struct watermark *watermark) {
    if (image->width < watermark->width || image->height < watermark->height) {
        fprintf(stderr, "Watermark is too large for image\n");
        return NULL;
    }

    struct image *watermarked_image = malloc(sizeof(struct image));
    watermarked_image->width = image->width;
    watermarked_image->height = image->height;
    watermarked_image->data = malloc(image->width * image->height * sizeof(double complex));

    for (int i = 0; i < image->width * image->height; i++) {
        watermarked_image->data[i] = image->data[i] + watermark->data[i];
    }

    return watermarked_image;
}

struct watermark *extract_watermark(const struct image *image, const struct watermark *watermark) {
    if (image->width < watermark->width || image->height < watermark->height) {
        fprintf(stderr, "Watermark is too large for image\n");
        return NULL;
    }

    struct watermark *extracted_watermark = malloc(sizeof(struct watermark));
    extracted_watermark->width = watermark->width;
    extracted_watermark->height = watermark->height;
    extracted_watermark->data = malloc(watermark->width * watermark->height * sizeof(double complex));

    for (int i = 0; i < watermark->width * watermark->height; i++) {
        extracted_watermark->data[i] = image->data[i] - watermark->data[i];
    }

    return extracted_watermark;
}

int main(int argc, char **argv) {
    if (argc != 5) {
        fprintf(stderr, "Usage: %s <image> <watermark> <output> <operation>\n", argv[0]);
        return 1;
    }

    const char *image_filename = argv[1];
    const char *watermark_filename = argv[2];
    const char *output_filename = argv[3];
    const char *operation = argv[4];

    struct image *image = read_image(image_filename);
    if (image == NULL) {
        return 1;
    }

    struct watermark *watermark = read_watermark(watermark_filename);
    if (watermark == NULL) {
        free(image);
        return 1;
    }

    struct image *watermarked_image = NULL;
    struct watermark *extracted_watermark = NULL;

    if (strcmp(operation, "embed") == 0) {
        watermarked_image = embed_watermark(image, watermark);
        if (watermarked_image == NULL) {
            free(image);
            free(watermark);
            return 1;
        }
    } else if (strcmp(operation, "extract") == 0) {
        extracted_watermark = extract_watermark(image, watermark);
        if (extracted_watermark == NULL) {
            free(image);
            free(watermark);
            return 1;
        }
    } else {
        fprintf(stderr, "Invalid operation: %s\n", operation);
        free(image);
        free(watermark);
        return 1;
    }

    if (strcmp(operation, "embed") == 0) {
        write_image(output_filename, watermarked_image);
    } else if (strcmp(operation, "extract") == 0) {
        write_watermark(output_filename, extracted_watermark);
    }

    free(image);
    free(watermark);
    if (strcmp(operation, "embed") == 0) {
        free(watermarked_image);
    } else if (strcmp(operation, "extract") == 0) {
        free(extracted_watermark);
    }

    return 0;
}