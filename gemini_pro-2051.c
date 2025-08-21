//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>

#define DATA_SIZE               1000
#define WATERMARK_SIZE            10
#define MESSAGE_SIZE             (WATERMARK_SIZE / 8)
#define DEFAULT_EMBEDDED_MESSAGE "CYBERNETIX"

typedef uint8_t u8;

u8 data[DATA_SIZE];
u8 watermark[WATERMARK_SIZE];
u8 message[MESSAGE_SIZE];

void generate_data() {
    for (u8 i = 0; i < DATA_SIZE; i++) {
        data[i] = rand() % 256;
    }
}

void generate_watermark() {
    for (u8 i = 0; i < WATERMARK_SIZE; i++) {
        watermark[i] = rand() % 2;
    }
}

void generate_message() {
    for (u8 i = 0; i < MESSAGE_SIZE; i++) {
        message[i] = DEFAULT_EMBEDDED_MESSAGE[i];
    }
}

void embed_watermark() {
    u8 mask = 0x80;
    for (u8 i = 0, j = 0; i < WATERMARK_SIZE; i++, j++) {
        if (watermark[i]) {
            data[j] |= mask;
        }
        mask >>= 1;
        if (mask == 0) {
            mask = 0x80;
            j++;
        }
    }
}

void extract_watermark() {
    u8 mask = 0x80;
    for (u8 i = 0, j = 0; i < WATERMARK_SIZE; i++, j++) {
        if (data[j] & mask) {
            watermark[i] = 1;
        }
        mask >>= 1;
        if (mask == 0) {
            mask = 0x80;
            j++;
        }
    }
}

void decode_message() {
    for (u8 i = 0; i < MESSAGE_SIZE; i++) {
        for (u8 j = 0; j < 8; j++) {
            if (watermark[i * 8 + j]) {
                message[i] |= (1 << j);
            }
        }
    }
}

void print_data() {
    printf("Data:\n");
    for (u8 i = 0; i < DATA_SIZE; i++) {
        printf("%02x ", data[i]);
    }
    printf("\n");
}

void print_watermark() {
    printf("Watermark:\n");
    for (u8 i = 0; i < WATERMARK_SIZE; i++) {
        printf("%d", watermark[i]);
    }
    printf("\n");
}

void print_message() {
    printf("Decoded Message: \"%s\"\n", message);
}

int main() {
    srand(time(NULL));
    generate_data();
    generate_watermark();
    generate_message();

    embed_watermark();
    extract_watermark();
    decode_message();

    print_data();
    print_watermark();
    print_message();

    return 0;
}