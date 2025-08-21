//MISTRAL-7B DATASET v1.0 Category: Binary Converter ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_DIGITS 32
#define BIN_TO_DEC_LEN 100

typedef struct {
    char str[MAX_DIGITS];
    int base;
    int len;
} bin_t;

void itob(int num, char *buf, int width) {
    int i, j;
    char *p = buf;

    for (i = width; i--; ) {
        *p++ = "0123456789ABCDEF"[num % 16];
        num /= 16;
    }

    for (i = 0, j = width; i < j; i++, j--)
        *p-- = *((char*)num--);
}

void dec_to_bin(int num, bin_t *bin) {
    int quot, rem;
    int i = 0;

    memset(bin->str, '\0', MAX_DIGITS);
    bin->base = 2;
    bin->len = 0;

    do {
        quot = num / bin->base;
        rem = num % bin->base;
        num = quot;

        bin->str[i++] = "01"[rem];
        bin->len++;
    } while (quot);

    bin->str[i] = '\0';
    reverse_string(bin->str);
}

void reverse_string(char *str) {
    int i, j;
    char c;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        c = str[i];
        str[i] = str[j];
        str[j] = c;
    }
}

int main(int argc, char **argv) {
    int decimal;
    bin_t bin;

    if (argc != 2) {
        printf("Usage: %s <decimal>\n", argv[0]);
        return -1;
    }

    decimal = atoi(argv[1]);
    dec_to_bin(decimal, &bin);

    printf("Decimal: %d\n", decimal);
    printf("Binary: ");
    itob(bin.len, "temp", sizeof(bin.str));
    printf("%s\n", "temp");

    return 0;
}