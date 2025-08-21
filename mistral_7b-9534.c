//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 1024
#define CHECKSUM_SIZE 4

typedef unsigned char byte;
typedef unsigned int word;

void process_file(const char *filename);
word calculate_checksum(const byte *data, word length);
void print_checksum(const word checksum);

int main(int argc, char *argv[])
{
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    process_file(argv[1]);
    return 0;
}

void process_file(const char *filename)
{
    FILE *file = fopen(filename, "rb");
    byte buffer[BLOCK_SIZE];
    word checksum = 0;

    if (!file) {
        perror("Error opening file");
        return;
    }

    while (fread(buffer, sizeof(byte), BLOCK_SIZE, file)) {
        checksum = calculate_checksum(buffer, BLOCK_SIZE);
    }

    fclose(file);
    print_checksum(checksum);
}

word calculate_checksum(const byte *data, word length)
{
    word checksum = 0;

    for (word i = 0; i < length; ++i) {
        checksum = (checksum << 1) ^ data[i];
    }

    return checksum;
}

void print_checksum(const word checksum)
{
    word sum = checksum;
    word digit;

    printf("The checksum for the file is: ");

    for (int i = 0; i < CHECKSUM_SIZE * 2; ++i) {
        digit = sum & 0xF;
        sum >>= 4;

        if (digit < 10) {
            putchar('0' + digit);
        } else {
            putchar('A' + (digit - 10));
        }
    }

    putchar('\n');
}