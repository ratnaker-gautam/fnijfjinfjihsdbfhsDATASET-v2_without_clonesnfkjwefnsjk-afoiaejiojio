//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <math.h>

#define LSB_BIT_MASK 0x01

typedef struct {
    uint8_t *data;
    size_t size;
} Image;

typedef struct {
    uint8_t *data;
    size_t size;
    bool *watermark;
    size_t watermark_size;
} WatermarkedImage;

Image *read_image(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        perror("Error opening image file");
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    size_t size = ftell(file);
    fseek(file, 0, SEEK_SET);

    uint8_t *data = malloc(size);
    if (data == NULL) {
        perror("Error allocating memory for image data");
        fclose(file);
        return NULL;
    }

    if (fread(data, size, 1, file) != 1) {
        perror("Error reading image data");
        free(data);
        fclose(file);
        return NULL;
    }

    fclose(file);

    Image *image = malloc(sizeof(Image));
    if (image == NULL) {
        perror("Error allocating memory for image structure");
        free(data);
        return NULL;
    }

    image->data = data;
    image->size = size;

    return image;
}

bool *create_watermark(const char *text, size_t *size) {
    size_t num_bytes = (strlen(text) + 7) / 8;
    bool *watermark = malloc(num_bytes);
    if (watermark == NULL) {
        perror("Error allocating memory for watermark");
        *size = 0;
        return NULL;
    }

    for (size_t i = 0; i < num_bytes; i++) {
        watermark[i] = false;
    }

    size_t bit_offset = 0;
    for (size_t i = 0; i < strlen(text); i++) {
        uint8_t byte = text[i];
        for (size_t j = 0; j < 8; j++) {
            watermark[bit_offset / 8] |= ((byte >> j) & LSB_BIT_MASK) << (bit_offset % 8);
            bit_offset++;
        }
    }

    *size = num_bytes;
    return watermark;
}

WatermarkedImage *watermark_image(const Image *image, const bool *watermark, size_t watermark_size) {
    WatermarkedImage *watermarked_image = malloc(sizeof(WatermarkedImage));
    if (watermarked_image == NULL) {
        perror("Error allocating memory for watermarked image structure");
        return NULL;
    }

    watermarked_image->data = malloc(image->size);
    if (watermarked_image->data == NULL) {
        perror("Error allocating memory for watermarked image data");
        free(watermarked_image);
        return NULL;
    }

    watermarked_image->size = image->size;
    watermarked_image->watermark = malloc(watermark_size);
    if (watermarked_image->watermark == NULL) {
        perror("Error allocating memory for watermark data");
        free(watermarked_image->data);
        free(watermarked_image);
        return NULL;
    }

    watermarked_image->watermark_size = watermark_size;

    memcpy(watermarked_image->data, image->data, image->size);
    memcpy(watermarked_image->watermark, watermark, watermark_size);

    for (size_t i = 0; i < watermark_size; i++) {
        uint8_t byte = watermarked_image->data[i];
        size_t bit_offset = i * 8;
        for (size_t j = 0; j < 8; j++) {
            bool bit = watermarked_image->watermark[i] & (1 << j);
            if (bit) {
                byte |= 1 << j;
            } else {
                byte &= ~(1 << j);
            }
            watermarked_image->data[i] = byte;
        }
    }

    return watermarked_image;
}

bool *extract_watermark(const WatermarkedImage *image, size_t *size) {
    size_t num_bytes = image->watermark_size;
    bool *watermark = malloc(num_bytes);
    if (watermark == NULL) {
        perror("Error allocating memory for watermark");
        *size = 0;
        return NULL;
    }

    for (size_t i = 0; i < num_bytes; i++) {
        watermark[i] = false;
    }

    size_t bit_offset = 0;
    for (size_t i = 0; i < num_bytes; i++) {
        for (size_t j = 0; j < 8; j++) {
            bool bit = (image->data[i] >> j) & LSB_BIT_MASK;
            watermark[i] |= bit << (bit_offset % 8);
            bit_offset++;
        }
    }

    *size = num_bytes;
    return watermark;
}

void write_image(const WatermarkedImage *image, const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        perror("Error opening image file");
        return;
    }

    if (fwrite(image->data, image->size, 1, file) != 1) {
        perror("Error writing image data");
        fclose(file);
        return;
    }

    fclose(file);
}

void free_image(Image *image) {
    free(image->data);
    free(image);
}

void free_watermarked_image(WatermarkedImage *image) {
    free(image->data);
    free(image->watermark);
    free(image);
}

int main() {
    const char *image_filename = "image.bmp";
    const char *text = "This is a watermark";

    Image *image = read_image(image_filename);
    if (image == NULL) {
        return EXIT_FAILURE;
    }

    size_t watermark_size;
    bool *watermark = create_watermark(text, &watermark_size);
    if (watermark == NULL) {
        free_image(image);
        return EXIT_FAILURE;
    }

    WatermarkedImage *watermarked_image = watermark_image(image, watermark, watermark_size);
    if (watermarked_image == NULL) {
        free_image(image);
        free(watermark);
        return EXIT_FAILURE;
    }

    const char *watermarked_image_filename = "watermarked_image.bmp";
    write_image(watermarked_image, watermarked_image_filename);

    size_t extracted_watermark_size;
    bool *extracted_watermark = extract_watermark(watermarked_image, &extracted_watermark_size);
    if (extracted_watermark == NULL) {
        free_image(image);
        free(watermark);
        free_watermarked_image(watermarked_image);
        return EXIT_FAILURE;
    }

    char *extracted_text = malloc(extracted_watermark_size * 8 + 1);
    if (extracted_text == NULL) {
        perror("Error allocating memory for extracted text");
        free_image(image);
        free(watermark);
        free_watermarked_image(watermarked_image);
        free(extracted_watermark);
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < extracted_watermark_size; i++) {
        uint8_t byte = 0;
        for (size_t j = 0; j < 8; j++) {
            if (extracted_watermark[i] & (1 << j)) {
                byte |= 1 << j;
            }
        }
        extracted_text[i] = byte;
    }
    extracted_text[extracted_watermark_size * 8] = '\0';

    printf("Extracted watermark: %s\n", extracted_text);

    free_image(image);
    free(watermark);
    free_watermarked_image(watermarked_image);
    free(extracted_watermark);
    free(extracted_text);

    return EXIT_SUCCESS;
}