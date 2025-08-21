//Gemma-7B DATASET v1.0 Category: Digital Watermarking ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_WATERMARK_LENGTH 256

typedef struct watermark_data {
    char *watermark;
    int watermark_length;
    int strength;
} watermark_data;

 watermark_data watermark_create(char *watermark, int watermark_length, int strength) {
    watermark_data data;

    data.watermark = malloc(sizeof(char) * (watermark_length + 1));
    data.watermark_length = watermark_length;
    data.strength = strength;

    strcpy(data.watermark, watermark);

    return data;
}

void watermark_embed( watermark_data data, unsigned char *image, int image_size) {
    int i, j, k, l;
    int watermark_offset = 0;
    int embedding_strength = data.strength;

    for (i = 0; i < image_size; i++) {
        for (j = 0; j < data.watermark_length; j++) {
            k = (i + watermark_offset) % data.watermark_length;
            l = (j + watermark_offset) % data.watermark_length;

            image[i] ^= (data.watermark[k] & 0x0f) * embedding_strength;
        }

        watermark_offset++;
    }
}

int main() {
    char *watermark = "Secret Message";
    int watermark_length = strlen(watermark);
    int strength = 50;

    watermark_data data = watermark_create(watermark, watermark_length, strength);

    unsigned char *image = malloc(1024);
    memset(image, 0, 1024);

    watermark_embed(data, image, 1024);

    free(image);
    free(data.watermark);

    return 0;
}