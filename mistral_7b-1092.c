//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: innovative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define CHECKSUM_SIZE 2

typedef unsigned char byte;
typedef unsigned short word;

void my_checksum(byte *buffer, size_t length, byte *checksum) {
    word sum = 0xFFFF;
    size_t i;

    for (i = 0; i < length; i++) {
        sum += buffer[i];
        if (sum & 0x0001)
            sum = (sum & 0xFFFE) + (sum >> 1);
    }

    *checksum++ = (byte)(sum & 0x00FF);
    *checksum = (byte)((sum >> 8) & 0x00FF);
}

int main(void) {
    size_t hex_len, i;
    byte *hex, *data, checksum[CHECKSUM_SIZE];
    const char *input = "321A2B0D0A1C2E0F";

    hex_len = strlen(input) / 2;
    hex = malloc(hex_len * 2 + 1);
    data = malloc(hex_len * 2);

    strncpy(hex, input, hex_len * 2);
    hex[hex_len * 2] = '\0';

    for (i = 0; i < hex_len; i++) {
        sscanf(hex + i * 2, "%2hhx", data + i * 2);
    }

    my_checksum(data, hex_len * 2, checksum);

    printf("Input Hex : ");
    for (i = 0; i < hex_len * 2; i++) {
        printf("%02X ", hex[i]);
    }
    printf("\n");

    printf("Checksum  : ");
    for (i = 0; i < CHECKSUM_SIZE; i++) {
        printf("%02X ", checksum[i]);
    }
    printf("\n");

    free(hex);
    free(data);
    return 0;
}