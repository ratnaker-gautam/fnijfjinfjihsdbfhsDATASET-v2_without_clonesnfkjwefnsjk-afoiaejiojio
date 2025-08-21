//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 1024
#define NUM_BITS 8
#define NUM_BYTES (SIZE/NUM_BITS)

unsigned char data[SIZE];
unsigned char mask[NUM_BYTES];

void init() {
    for (int i = 0; i < SIZE; i++) {
        data[i] = rand() % 256;
    }
    for (int i = 0; i < NUM_BYTES; i++) {
        mask[i] = 0xff;
    }
}

void set_bit(int bit_num) {
    int byte_num = bit_num / NUM_BITS;
    int bit_pos = bit_num % NUM_BITS;
    mask[byte_num] |= (1 << bit_pos);
}

void unset_bit(int bit_num) {
    int byte_num = bit_num / NUM_BITS;
    int bit_pos = bit_num % NUM_BITS;
    mask[byte_num] &= ~(1 << bit_pos);
}

void print_data() {
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");
}

int main() {
    init();
    print_data();

    set_bit(42);
    set_bit(69);
    set_bit(420);
    print_data();

    unset_bit(42);
    unset_bit(69);
    unset_bit(420);
    print_data();

    return 0;
}