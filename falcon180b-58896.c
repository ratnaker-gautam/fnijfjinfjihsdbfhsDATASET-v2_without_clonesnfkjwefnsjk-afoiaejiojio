//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECKSUM_LENGTH 16

/*
 * This function calculates the checksum of the given data using the CRC-16 algorithm.
 * The checksum is stored in the given buffer.
 * Returns 0 on success, -1 on error.
 */
int calculate_checksum(const void *data, size_t data_length, unsigned char *checksum)
{
    const unsigned char *p = data;
    unsigned char crc = 0x0000;

    while (data_length--) {
        crc = crc ^ *p++;
        for (int i = 0; i < 8; i++) {
            if (crc & 1) {
                crc = (crc >> 1) ^ 0xA001;
            } else {
                crc >>= 1;
            }
        }
    }

    *checksum = crc;

    return 0;
}

int main()
{
    // Example data to calculate checksum for
    const char *data = "Hello, world!";
    size_t data_length = strlen(data);

    // Buffer to store checksum
    unsigned char checksum[CHECKSUM_LENGTH];

    // Calculate checksum
    if (calculate_checksum(data, data_length, checksum)!= 0) {
        printf("Error: Failed to calculate checksum.\n");
        return 1;
    }

    // Print checksum
    printf("Checksum: ");
    for (int i = 0; i < CHECKSUM_LENGTH; i++) {
        printf("%02X ", checksum[i]);
    }
    printf("\n");

    return 0;
}