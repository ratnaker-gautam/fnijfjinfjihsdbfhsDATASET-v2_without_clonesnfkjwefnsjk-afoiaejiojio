//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: genius
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#define M 4
#define N 16

typedef struct {
    uint32_t len;
    uint8_t data[M];
} packet_t;

// Compression function
packet_t* compress(packet_t* packets, int num_packets) {
    int i, j, k;
    packet_t* cur, *next;
    uint8_t temp[N];
    uint32_t prev_len = 0;

    // Initialize compression buffer
    for (i = 0; i < num_packets; i++) {
        packets[i].len = 0;
        memset(packets[i].data, 0, M);
    }

    // Compress packets
    for (i = 0; i < num_packets; i++) {
        cur = &packets[i];
        next = &packets[i + 1];

        // Find repeated sequences
        for (j = 0; j < M; j++) {
            if (cur->data[j] == 0) {
                // Mark repeated sequence
                cur->data[j] = 1;
                prev_len = j;
                break;
            }
        }

        // Compress repeated sequence
        for (k = prev_len; k < M; k++) {
            if (cur->data[k] == 1) {
                cur->data[k] = 0;
                cur->len += k - prev_len;
                prev_len = k;
            }
        }

        // Update next packet's length
        next->len = cur->len;

        // Copy non-repeated elements
        for (j = prev_len; j < M; j++) {
            if (cur->data[j] != 0) {
                next->data[j - prev_len] = cur->data[j];
            }
        }
    }

    return packets;
}

// Decompression function
void decompress(packet_t* packets, int num_packets) {
    int i, j, k;
    packet_t* cur, *next;
    uint8_t temp[N];
    uint32_t prev_len = 0;

    // Initialize decompression buffer
    for (i = 0; i < num_packets; i++) {
        packets[i].len = 0;
        memset(packets[i].data, 0, M);
    }

    // Decompress packets
    for (i = 0; i < num_packets; i++) {
        cur = &packets[i];
        next = &packets[i + 1];

        // Find repeated sequence
        for (j = 0; j < M; j++) {
            if (cur->data[j] == 1) {
                // Mark repeated sequence
                cur->data[j] = 0;
                prev_len = j;
                break;
            }
        }

        // Decompress repeated sequence
        for (k = prev_len; k < M; k++) {
            if (cur->data[k] == 0) {
                cur->data[k] = 1;
                cur->len += k - prev_len;
                prev_len = k;
            }
        }

        // Update next packet's length
        next->len = cur->len;

        // Copy non-repeated elements
        for (j = prev_len; j < M; j++) {
            if (cur->data[j] != 0) {
                next->data[j - prev_len] = cur->data[j];
            }
        }
    }
}

int main() {
    packet_t packets[10];
    int num_packets = 10;

    // Generate random data
    for (int i = 0; i < num_packets; i++) {
        packets[i].len = rand() % (M - 1) + 1;
        for (int j = 0; j < M; j++) {
            packets[i].data[j] = (rand() % 2) ? 1 : 0;
        }
    }

    // Compress packets
    packet_t* compressed = compress(packets, num_packets);

    // Decompress packets
    decompress(compressed, num_packets);

    // Print original and decompressed data
    for (int i = 0; i < num_packets; i++) {
        printf("Original packet %d: %s\n", i, packets[i].data);
        printf("Decompressed packet %d: %s\n", i, compressed[i].data);
    }

    return 0;
}