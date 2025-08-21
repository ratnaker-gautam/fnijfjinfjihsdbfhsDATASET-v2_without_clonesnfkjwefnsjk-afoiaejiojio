//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: standalone
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

// Calculate the checksum of a given data buffer using the specified algorithm
uint16_t checksum(uint8_t *data, size_t len, uint8_t algorithm)
{
    uint16_t result = 0;

    switch (algorithm)
    {
    case 0: // Simple sum checksum
        for (size_t i = 0; i < len; i++)
        {
            result += data[i];
        }
        break;

    case 1: // One's complement checksum
        for (size_t i = 0; i < len; i++)
        {
            result += data[i];
        }
        result = ~result;
        break;

    case 2: // Two's complement checksum
        for (size_t i = 0; i < len; i++)
        {
            result += data[i];
        }
        result = -(int16_t)result;
        break;

    case 3: // Fletcher's 16-bit checksum
        uint16_t sum1 = 0, sum2 = 0;
        for (size_t i = 0; i < len; i++)
        {
            sum1 += data[i];
            sum2 += sum1;
        }
        result = (sum2 << 8) | sum1;
        break;

    default:
        fprintf(stderr, "Invalid checksum algorithm: %u\n", algorithm);
        exit(EXIT_FAILURE);
    }

    return result;
}

int main(int argc, char *argv[])
{
    if (argc < 4)
    {
        fprintf(stderr, "Usage: %s <data> <length> <algorithm>\n", argv[0]);
        fprintf(stderr, "Data: Hexadecimal string representing the data to calculate the checksum of\n");
        fprintf(stderr, "Length: Decimal number specifying the length of the data in bytes\n");
        fprintf(stderr, "Algorithm: Decimal number specifying the checksum algorithm to use (0: simple sum, 1: one's complement, 2: two's complement, 3: Fletcher's 16-bit)\n");
        return EXIT_FAILURE;
    }

    // Parse the input arguments
    char *data_str = argv[1];
    size_t len = atoi(argv[2]);
    uint8_t algorithm = atoi(argv[3]);

    // Convert the hexadecimal data string to an array of bytes
    uint8_t *data = malloc(len);
    for (size_t i = 0; i < len; i++)
    {
        char hex[3] = {data_str[2 * i], data_str[2 * i + 1], '\0'};
        data[i] = strtol(hex, NULL, 16);
    }

    // Calculate the checksum
    uint16_t result = checksum(data, len, algorithm);

    // Print the checksum
    printf("Checksum: 0x%04X\n", result);

    // Free the allocated memory
    free(data);

    return EXIT_SUCCESS;
}