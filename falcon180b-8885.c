//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define W 512
#define H 512
#define KEY_SIZE 16

typedef struct {
    int x, y;
} Point;

typedef struct {
    char data[KEY_SIZE];
} Key;

void generate_key(Key *key) {
    for (int i = 0; i < KEY_SIZE; i++) {
        key->data[i] = rand() % 256;
    }
}

void embed_watermark(unsigned char *image, int image_size, Key *key) {
    int count = 0;
    for (int i = 0; i < image_size; i++) {
        if (i % 3 == 0) {
            image[i] ^= key->data[count++ % KEY_SIZE];
        }
    }
}

void extract_watermark(unsigned char *image, int image_size, Key *key) {
    int count = 0;
    for (int i = 0; i < image_size; i++) {
        if (i % 3 == 0) {
            unsigned char watermark = image[i] ^ key->data[count++ % KEY_SIZE];
            if (watermark!= 0) {
                printf("%d ", watermark);
            }
        }
    }
}

int main() {
    Key key;
    generate_key(&key);

    unsigned char image[W * H * 3];
    memset(image, 0, W * H * 3);

    for (int i = 0; i < W; i++) {
        for (int j = 0; j < H; j++) {
            int value = (i * j) % 256;
            image[(i * H + j) * 3] = value;
            image[(i * H + j) * 3 + 1] = value;
            image[(i * H + j) * 3 + 2] = value;
        }
    }

    embed_watermark(image, W * H * 3, &key);

    printf("Watermarked image:\n");
    for (int i = 0; i < W * H * 3; i++) {
        printf("%d ", image[i]);
    }

    extract_watermark(image, W * H * 3, &key);

    return 0;
}