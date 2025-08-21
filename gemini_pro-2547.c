//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: romantic
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define CHUNK_SIZE 64

typedef struct {
    uint32_t crc;
    uint8_t buffer[CHUNK_SIZE];
} checksum_state_t;

void checksum_init(checksum_state_t *state) {
    state->crc = 0xFFFFFFFF;
}

void checksum_update(checksum_state_t *state, const uint8_t *data, size_t len) {
    for (size_t i = 0; i < len; i++) {
        state->crc ^= data[i];
        for (int j = 0; j < 8; j++) {
            if (state->crc & 1) {
                state->crc = (state->crc >> 1) ^ 0xEDB88320;
            } else {
                state->crc >>= 1;
            }
        }
    }
}

void checksum_finalize(checksum_state_t *state) {
    state->crc ^= 0xFFFFFFFF;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "rb");
    if (fp == NULL) {
        perror("fopen");
        return 1;
    }

    checksum_state_t state;
    checksum_init(&state);

    uint8_t buffer[CHUNK_SIZE];
    size_t bytes_read;
    while ((bytes_read = fread(buffer, 1, CHUNK_SIZE, fp)) > 0) {
        checksum_update(&state, buffer, bytes_read);
    }

    if (ferror(fp)) {
        perror("fread");
        fclose(fp);
        return 1;
    }

    fclose(fp);

    checksum_finalize(&state);

    printf("Checksum: 0x%08X\n", state.crc);

    return 0;
}