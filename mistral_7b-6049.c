//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: future-proof
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include <math.h>
#include <stdlib.h>
#include <limits.h>
#include <inttypes.h>
#include <time.h>

typedef struct {
    uint8_t magic[4];
    size_t size;
} Header;

uint64_t my_checksum(const void* data, size_t size) {
    uint64_t sum = 0;
    const uint8_t* ptr = data;

    // Add magic number to checksum
    for (size_t i = 0; i < sizeof(Header); i++) {
        sum += ptr[i];
    }

    // Calculate checksum for data
    for (size_t i = sizeof(Header); i < size; i++) {
        sum = (sum << 8) | ((uint8_t)ptr[i]);
    }

    return sum;
}

void print_checksum(const void* data, size_t size) {
    uint64_t checksum = my_checksum(data, size);
    printf("Checksum: %" PRIu64 "\n", checksum);
}

bool is_valid_data(const void* data, size_t size) {
    Header header;
    memcpy(&header, data, sizeof(header));

    // Check magic number
    for (size_t i = 0; i < sizeof(header.magic); i++) {
        if (header.magic[i] != 0xCAFEBABE) {
            return false;
        }
    }

    // Check size
    if (size < header.size) {
        return false;
    }

    return true;
}

int main() {
    clock_t start = clock();

    const size_t data_size = 1024;
    uint8_t data[data_size];

    // Generate random data
    for (size_t i = 0; i < data_size; i++) {
        data[i] = rand() % 256;
    }

    // Add header with valid size
    Header header = {.magic = {0xCAFEBABE, 0xCAFEBABE, 0xCAFEBABE, 0xCAFEBABE}, .size = data_size};
    memcpy(data, &header, sizeof(header));

    print_checksum(data, data_size);

    // Modify data to check checksum calculation
    data[data_size - 1]++;

    printf("Modified data checksum: ");
    print_checksum(data, data_size);

    clock_t end = clock();
    printf("Elapsed time: %f seconds\n", (float)(end - start) / CLOCKS_PER_SEC);

    return 0;
}