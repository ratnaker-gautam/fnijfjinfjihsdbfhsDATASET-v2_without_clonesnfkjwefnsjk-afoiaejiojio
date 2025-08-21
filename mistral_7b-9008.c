//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define CHECKSUM_SIZE 4

typedef struct {
    unsigned char data[1024];
    unsigned char checksum[CHECKSUM_SIZE];
} Packet;

void generate_checksum(Packet *packet) {
    unsigned int sum = 0;

    for (int i = 0; i < 1024; ++i) {
        sum += packet->data[i];
    }

    for (int i = 0; i < CHECKSUM_SIZE; ++i) {
        packet->checksum[i] = (sum >> (8 * (CHECKSUM_SIZE - i - 1))) & 0xFF;
    }
}

int main(void) {
    Packet packet;
    char buffer[1024];

    printf("Enter the packet data (max 1024 bytes):\n");

    fgets(buffer, sizeof(buffer), stdin);

    // Remove newline character
    size_t newline_pos = strcspn(buffer, "\n");
    if (newline_pos > 0) {
        buffer[newline_pos] = '\0';
    }

    memcpy(packet.data, buffer, strlen(buffer));

    generate_checksum(&packet);

    printf("Packet data: ");
    for (int i = 0; i < 1024; ++i) {
        if (i > 0 && i % 16 == 0) {
            printf("\n%02x", packet.data[i]);
        } else {
            printf(" %02x", packet.data[i]);
        }
    }
    printf("\n");

    printf("Checksum: ");
    for (int i = 0; i < CHECKSUM_SIZE; ++i) {
        printf(" %02x", packet.checksum[i]);
    }
    printf("\n");

    return 0;
}