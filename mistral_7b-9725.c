//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BITS_IN_BYTE 8
#define BITS_PER_SYMBOL 2
#define NUM_BITS 100
#define PROBABILITY_OF_ERROR 0.1

typedef struct bit {
    int value;
    int received;
} Bit;

void generate_bits(Bit *bits) {
    for (int i = 0; i < NUM_BITS; i++) {
        bits[i].value = rand() % 2;
    }
}

void add_noise(Bit *bits) {
    for (int i = 0; i < NUM_BITS; i++) {
        if (bits[i].value == rand() % 2) {
            bits[i].value = !bits[i].value;
            bits[i].received = rand() % 2;
        } else {
            bits[i].received = bits[i].value;
        }
    }
}

void print_bits(Bit *bits) {
    for (int i = 0; i < NUM_BITS; i++) {
        printf("%d", bits[i].value);
    }
    printf(" Original: ");
    for (int i = 0; i < NUM_BITS; i++) {
        printf("%d", bits[i].received);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    Bit bits[NUM_BITS];
    generate_bits(bits);

    printf("Original data:\n");
    print_bits(bits);

    add_noise(bits);

    printf("\nReceived data with %f%% noise:\n", PROBABILITY_OF_ERROR * 100);
    print_bits(bits);

    int error_count = 0;
    for (int i = 0; i < NUM_BITS; i++) {
        if (bits[i].value != bits[i].received) {
            error_count++;
        }
    }

    printf("\nNumber of errors: %d\n", error_count);

    return 0;
}