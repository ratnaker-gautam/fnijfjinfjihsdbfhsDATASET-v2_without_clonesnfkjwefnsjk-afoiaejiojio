//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

typedef unsigned char byte;

byte calc_checksum(const void *buffer, size_t size) {
    byte sum = 0;
    const byte *ptr = buffer;

    while (size--)
        sum += *ptr++;

    return sum;
}

void print_hex(const void *buffer, size_t size) {
    const byte *ptr = buffer;
    int i;

    printf("[");
    for (i = 0; i < size; i++) {
        if (i > 0)
            printf(" ");
        printf("0x%02x", *ptr++);
    }
    printf("]\n");
}

bool is_valid_checksum(const void *buffer, size_t size, byte checksum) {
    byte new_checksum = calc_checksum(buffer, size);
    return new_checksum == checksum;
}

int main(void) {
    const char magic[] = "C Checksum Calculator v1.0";
    const char test[] = "This is a test message with a checksum of 0x55";
    const size_t test_size = sizeof(test);
    byte test_checksum;

    printf("%s\n\n", magic);

    printf("Input: %s (size: %zu)\n", test, test_size);
    print_hex(test, test_size);

    test_checksum = calc_checksum(test, test_size);
    printf("Checksum: 0x%02x\n", test_checksum);

    bool valid = is_valid_checksum(test, test_size, test_checksum);
    printf("Valid: %s\n", valid ? "true" : "false");

    return 0;
}