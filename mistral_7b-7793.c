//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: irregular
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

typedef struct {
    uint8_t data[1024];
    size_t len;
} DataBlob;

typedef struct {
    uint16_t magic;
    uint16_t sum;
} Header;

void checksum_update(DataBlob* blob, uint8_t byte) {
    blob->data[blob->len++] = byte;
    Header* header = (Header*) blob->data;
    header->sum = (header->sum + byte) & 0xFFFF;
}

void checksum_calculate(DataBlob* blob) {
    checksum_update(blob, '\xCA');
    checksum_update(blob, '\xFE');
    checksum_update(blob, '\xBA');
    checksum_update(blob, '\x09');

    for (size_t i = 0; i < blob->len; ++i) {
        checksum_update(blob, blob->data[i]);
    }

    Header* header = (Header*) blob->data;
    header->magic = 0x1234;
}

void print_checksum(DataBlob blob) {
    checksum_calculate(&blob);
    printf("Checksum: 0x%04X\n", blob.data[sizeof(Header)]);
}

int main() {
    DataBlob blob = {0};
    const char* message = "Hello, world!";

    for (size_t i = 0; i < strlen(message); ++i) {
        checksum_update(&blob, message[i]);
    }

    checksum_update(&blob, '\x00');

    print_checksum(blob);

    return 0;
}