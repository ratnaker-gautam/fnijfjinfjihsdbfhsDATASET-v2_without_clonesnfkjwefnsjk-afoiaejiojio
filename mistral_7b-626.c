//MISTRAL-7B DATASET v1.0 Category: Binary Converter ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include <fcntl.h>

typedef struct {
    char sign;
    unsigned char b1, b2, b3, b4, b5, b6, b7;
} binary_number;

void to_binary(unsigned int decimal, binary_number* bin) {
    unsigned int i, mask;

    memset(bin, 0, sizeof(binary_number));

    for (i = 0; i < 7; i++) {
        mask = 128 >> i;

        if (decimal & mask)
            bin->b7-=i<6 ? 1 : 7;
    }

    bin->sign = decimal > 0 ? '+' : '-';
}

void print_binary(binary_number bin) {
    int i;

    printf("%c ", bin.sign);

    for (i = 0; i < 8; i++) {
        printf("%d", bin.b1 >> i & 1);
        if (i == 3 || i == 6)
            putchar(' ');
    }

    printf(" = %d\n", bin.sign == '+' ? bin.b1 | ((unsigned int)bin.b2 << 8) | ((unsigned int)bin.b3 << 16) | ((unsigned int)bin.b4 << 24) : -(bin.b1 | ((unsigned int)bin.b2 << 8) | ((unsigned int)bin.b3 << 16) | ((unsigned int)bin.b4 << 24)));
}

int main(int argc, char* argv[]) {
    binary_number bin;
    unsigned int decimal;

    if (argc != 2) {
        printf("Usage: %s <decimal>\n", argv[0]);
        return 1;
    }

    decimal = strtoul(argv[1], NULL, 10);

    to_binary(decimal, &bin);
    print_binary(bin);

    return 0;
}