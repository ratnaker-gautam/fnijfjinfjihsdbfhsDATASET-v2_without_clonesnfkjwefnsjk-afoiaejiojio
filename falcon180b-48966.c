//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WATERMARK_SIZE 1024
#define IMAGE_SIZE (64 * 1024)

typedef struct {
    unsigned char data[WATERMARK_SIZE];
    int len;
} watermark_t;

watermark_t *create_watermark(const char *message) {
    watermark_t *watermark = malloc(sizeof(watermark_t));
    if (watermark == NULL) {
        return NULL;
    }

    int message_len = strlen(message);
    int watermark_len = message_len + 1;
    watermark->len = watermark_len;

    for (int i = 0; i < WATERMARK_SIZE; i++) {
        watermark->data[i] = rand() % 256;
    }

    strncpy(watermark->data, message, watermark_len);

    return watermark;
}

void embed_watermark(unsigned char *image, watermark_t *watermark) {
    int image_len = strlen((char *)image);
    int watermark_len = watermark->len;

    if (image_len < watermark_len) {
        printf("Image size is too small to embed the watermark.\n");
        return;
    }

    for (int i = 0; i < watermark_len; i++) {
        int pos = rand() % (image_len - watermark_len);
        image[pos + i] ^= watermark->data[i];
    }
}

void extract_watermark(unsigned char *image, watermark_t *watermark) {
    int image_len = strlen((char *)image);
    int watermark_len = watermark->len;

    if (image_len < watermark_len) {
        printf("Image size is too small to extract the watermark.\n");
        return;
    }

    for (int i = 0; i < watermark_len; i++) {
        int pos = rand() % (image_len - watermark_len);
        watermark->data[i] ^= image[pos + i];
    }

    printf("Watermark: %s\n", watermark->data);
}

int main() {
    watermark_t *watermark = create_watermark("This image is copyrighted!");
    unsigned char image[IMAGE_SIZE];

    for (int i = 0; i < IMAGE_SIZE; i++) {
        image[i] = rand() % 256;
    }

    embed_watermark(image, watermark);

    for (int i = 0; i < IMAGE_SIZE; i++) {
        printf("%d ", image[i]);
    }

    printf("\n");

    extract_watermark(image, watermark);

    return 0;
}