//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHUNK_SIZE 1024

typedef struct {
    unsigned char *data;
    size_t len;
} chunk_t;

typedef struct {
    unsigned char *data;
    size_t len;
    unsigned int crc;
} packet_t;

int read_file(const char *filename, chunk_t *chunk) {
    FILE *fp;
    size_t bytes_read;

    fp = fopen(filename, "rb");
    if (fp == NULL) {
        return -1;
    }

    chunk->data = malloc(CHUNK_SIZE);
    if (chunk->data == NULL) {
        fclose(fp);
        return -1;
    }

    chunk->len = 0;
    while ((bytes_read = fread(chunk->data + chunk->len, 1, CHUNK_SIZE, fp)) > 0) {
        chunk->len += bytes_read;
    }

    fclose(fp);

    return 0;
}

void free_chunk(chunk_t *chunk) {
    free(chunk->data);
}

void calculate_crc(packet_t *packet) {
    unsigned int crc = 0xFFFFFFFF;
    unsigned char *data = packet->data;
    size_t len = packet->len;

    for (size_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (int j = 0; j < 8; j++) {
            if (crc & 1) {
                crc = (crc >> 1) ^ 0xEDB88320;
            } else {
                crc >>= 1;
            }
        }
    }

    packet->crc = ~crc;
}

void print_packet(packet_t *packet) {
    printf("Packet data: ");
    for (size_t i = 0; i < packet->len; i++) {
        printf("%02X ", packet->data[i]);
    }
    printf("\n");

    printf("Packet CRC: %08X\n", packet->crc);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return -1;
    }

    chunk_t chunk;
    if (read_file(argv[1], &chunk) != 0) {
        printf("Error reading file\n");
        return -1;
    }

    packet_t packet;
    packet.data = chunk.data;
    packet.len = chunk.len;
    calculate_crc(&packet);

    print_packet(&packet);

    free_chunk(&chunk);

    return 0;
}