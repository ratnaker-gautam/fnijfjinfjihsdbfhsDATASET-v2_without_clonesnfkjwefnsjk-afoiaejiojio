//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: immersive
#include <stdio.h>
#include <stdint.h>
#include <string.h>

typedef uint8_t byte;

// Function to calculate checksum using Fletcher's algorithm
void fletcher16(const void *buffer, size_t size, uint16_t *checksum) {
    const byte *data = buffer;
    uint16_t s1 = 0xFFFF, s2 = 0;

    while (size--) {
        s1 = s1 + *data++;
        s2 = s2 + s1;
    }

    *checksum = s1;
    *(checksum + 1) = s2;
}

int main() {
    char input[] = "Once upon a time, in a land far, far away, there was a young boy named Jack.";
    size_t input_size = strlen(input);

    uint16_t checksum[2];

    printf("Input string: %s\n", input);

    // Calculate checksum of the input string
    fletcher16(input, input_size, checksum);

    printf("Checksum (little-endian): ");
    printf("%04x %04x\n", checksum[0], checksum[1]);

    // Verify checksum of the input string
    const char test_string[] = "Once upon a time, in a land far, far away, there was a young boy named Jack.";
    size_t test_size = strlen(test_string);
    uint16_t test_checksum[2];

    fletcher16(test_string, test_size, test_checksum);

    if (checksum[0] == test_checksum[0] && checksum[1] == test_checksum[1]) {
        printf("Checksum verification successful!\n");
    } else {
        printf("Checksum verification failed!\n");
        printf("Input: %s\n", input);
        printf("Calculated checksum: %04x %04x\n", checksum[0], checksum[1]);
        printf("Test: %s\n", test_string);
        printf("Test checksum: %04x %04x\n", test_checksum[0], test_checksum[1]);
    }

    return 0;
}