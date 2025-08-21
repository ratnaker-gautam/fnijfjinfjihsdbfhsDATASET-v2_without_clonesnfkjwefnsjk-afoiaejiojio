//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

struct bitmask_field {
    union {
        unsigned long long int value;
        struct {
            unsigned int  f0: 1;
            unsigned int  f1: 1;
            unsigned int  f2: 1;
            unsigned int  f3: 1;
            unsigned int  f4: 1;
            unsigned int  f5: 1;
            unsigned int  f6: 1;
            unsigned int  f7: 1;
            unsigned int  f8: 1;
            unsigned int  f9: 1;
            unsigned int f10: 1;
            unsigned int f11: 1;
            unsigned int f12: 1;
            unsigned int f13: 1;
            unsigned int f14: 1;
            unsigned int f15: 1;
            unsigned int f16: 1;
        };
    };
};

int main() {
    struct bitmask_field bitmask;

    bitmask.value = 0b10101010101010101010101010101010;

    printf("bitmask.value        = 0x%llx\n", bitmask.value);
    printf("bitmask.f0           = %u\n", bitmask.f0);
    printf("bitmask.f1           = %u\n", bitmask.f1);
    printf("bitmask.f2           = %u\n", bitmask.f2);
    printf("bitmask.f3           = %u\n", bitmask.f3);
    printf("bitmask.f4           = %u\n", bitmask.f4);
    printf("bitmask.f5           = %u\n", bitmask.f5);
    printf("bitmask.f6           = %u\n", bitmask.f6);
    printf("bitmask.f7           = %u\n", bitmask.f7);
    printf("bitmask.f8           = %u\n", bitmask.f8);
    printf("bitmask.f9           = %u\n", bitmask.f9);
    printf("bitmask.f10          = %u\n", bitmask.f10);
    printf("bitmask.f11          = %u\n", bitmask.f11);
    printf("bitmask.f12          = %u\n", bitmask.f12);
    printf("bitmask.f13          = %u\n", bitmask.f13);
    printf("bitmask.f14          = %u\n", bitmask.f14);
    printf("bitmask.f15          = %u\n", bitmask.f15);
    printf("bitmask.f16          = %u\n", bitmask.f16);

    return 0;
}