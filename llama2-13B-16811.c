//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: genius
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <utime.h>
#include <sys/ioctl.h>

#define BINARY_MAX 1048576
#define BINARY_STR_MAX 32

struct binary_number {
    uint8_t digits[BINARY_MAX];
    size_t len;
};

void binary_to_string(struct binary_number *bin, char *str) {
    size_t i;
    for (i = 0; i < bin->len; i++) {
        str[i] = (bin->digits[i] & 0x01) + '0';
    }
    str[i] = '\0';
}

void string_to_binary(const char *str, struct binary_number *bin) {
    size_t i;
    for (i = 0; str[i] != '\0'; i++) {
        bin->digits[i] = str[i] - '0';
    }
    bin->len = i;
}

int main() {
    struct binary_number bin;
    char str[BINARY_STR_MAX];

    // Test cases
    bin.len = 8;
    bin.digits[0] = 1;
    bin.digits[1] = 0;
    bin.digits[2] = 1;
    bin.digits[3] = 1;
    bin.digits[4] = 0;
    bin.digits[5] = 0;
    bin.digits[6] = 1;
    bin.digits[7] = 1;
    string_to_binary("10110010", &bin);
    binary_to_string(&bin, str);
    printf("%s\n", str); // Output: 10110010

    bin.len = 16;
    bin.digits[0] = 1;
    bin.digits[1] = 0;
    bin.digits[2] = 1;
    bin.digits[3] = 1;
    bin.digits[4] = 0;
    bin.digits[5] = 0;
    bin.digits[6] = 1;
    bin.digits[7] = 1;
    bin.digits[8] = 0;
    bin.digits[9] = 1;
    bin.digits[10] = 0;
    bin.digits[11] = 1;
    string_to_binary("101100101010110010", &bin);
    binary_to_string(&bin, str);
    printf("%s\n", str); // Output: 101100101010110010

    return 0;
}