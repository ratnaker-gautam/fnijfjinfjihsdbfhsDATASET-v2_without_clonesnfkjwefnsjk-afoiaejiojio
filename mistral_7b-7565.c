//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 1024

// Function to calculate checksum of a given buffer
unsigned int calc_checksum(const unsigned char *buffer, size_t length) {
    unsigned int checksum = 0xFFFF;

    for (size_t i = 0; i < length; i++) {
        checksum ^= buffer[i];
    }

    return checksum;
}

// Function to print the checksum in hexadecimal format
void print_checksum(unsigned int checksum) {
    char hex[3] = {0};

    for (int i = 16; i >= 0; i-- ) {
        hex[0] = "0123456789ABCDEF"[(checksum >> (i * 4)) & 0xF];
        hex[1] = "0123456789ABCDEF"[(checksum >> ((i - 1) * 4)) & 0xF];
        putchar(hex[0]);
        putchar(hex[1]);
    }

    putchar(' ');
}

// Function to read data from standard input in hexadecimal format
int read_hex_input(char *buffer, size_t size) {
    size_t i = 0;

    for (; i < size; ) {
        int c = getchar();

        if (c == EOF) {
            break;
        }

        if (isspace(c)) {
            continue;
        }

        if (isdigit(c)) {
            buffer[i++] = c;
            buffer[i] = getchar();

            if (!isdigit(buffer[i])) {
                i--;
            } else {
                i++;
            }
        } else if (isxdigit(c)) {
            buffer[i++] = c;
            buffer[i] = getchar();

            if (!isxdigit(buffer[i])) {
                i--;
            } else {
                buffer[i++] += ((isdigit(buffer[i - 1]) ? 0 : 9) + (isdigit(c) ? c - '0' : c - 'A' + 10));
            }
        } else {
            putchar('\n');
            putchar('Error: Invalid character\n');
            return -1;
        }
    }

    buffer[i] = '\0';

    return i;
}

int main() {
    unsigned char buffer[MAX_BUFFER_SIZE];
    size_t length = 0;

    printf("Enter data in hexadecimal format: ");

    length = read_hex_input(buffer, MAX_BUFFER_SIZE);

    if (length < 0) {
        return 1;
    }

    for (size_t i = 0; i < length; i++) {
        putchar(buffer[i]);
    }

    printf(" Checksum: ");
    print_checksum(calc_checksum(buffer, length));

    return 0;
}