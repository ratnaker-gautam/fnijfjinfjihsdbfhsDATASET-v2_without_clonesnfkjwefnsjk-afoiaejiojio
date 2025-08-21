//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#define MAX_LENGTH 1024
#define BITS_PER_BYTE 8

typedef struct {
    uint8_t length;
    uint8_t data[MAX_LENGTH];
} data_struct;

void compress(data_struct *data) {
    uint8_t *ptr = data->data;
    uint8_t *end = ptr + data->length;
    uint8_t byte, prev_byte, next_byte;
    uint16_t run_length = 0;

    while (ptr < end) {
        byte = *ptr++;
        prev_byte = byte;

        if (prev_byte == byte) {
            run_length++;
            if (run_length > 4) {
                // Store the run length as a single byte
                *ptr = (uint8_t)run_length;
                ptr++;
                run_length = 0;
            }
        } else {
            // End of run, store the previous byte
            *ptr = (uint8_t)prev_byte;
            ptr++;
            run_length = 0;
        }
    }

    // Store the remaining bytes
    while (ptr < end) {
        *ptr = *ptr++;
    }
}

int main() {
    data_struct data = {0};
    data.length = 10;
    data.data[0] = 0x01;
    data.data[1] = 0x02;
    data.data[2] = 0x03;
    data.data[3] = 0x04;
    data.data[4] = 0x05;
    data.data[5] = 0x06;
    data.data[6] = 0x07;
    data.data[7] = 0x08;
    data.data[8] = 0x09;
    data.data[9] = 0x0A;

    compress(&data);

    // Print the compressed data
    for (uint8_t i = 0; i < data.length; i++) {
        printf("%02x", data.data[i]);
    }

    return 0;
}