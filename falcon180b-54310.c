//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: creative
#include <stdio.h>
#include <stdlib.h>

#define NUM_BITS 8
#define NUM_BYTES (NUM_BITS / 8)

unsigned char input_byte[NUM_BYTES];
unsigned char output_byte[NUM_BYTES];
unsigned char ones_byte[NUM_BYTES];
unsigned char zeros_byte[NUM_BYTES];

void set_byte(unsigned char *byte, int value) {
    for (int i = 0; i < NUM_BYTES; i++) {
        byte[i] = (value >> (i * 8)) & 0xff;
    }
}

void print_byte(unsigned char *byte) {
    for (int i = 0; i < NUM_BYTES; i++) {
        printf("%d ", byte[i]);
    }
    printf("\n");
}

int main() {
    // set input byte
    set_byte(input_byte, 0b11001010);
    printf("Input byte: ");
    print_byte(input_byte);

    // set ones byte
    set_byte(ones_byte, 0xff);
    printf("Ones byte: ");
    print_byte(ones_byte);

    // ones complement
    for (int i = 0; i < NUM_BYTES; i++) {
        output_byte[i] = ~input_byte[i] & ones_byte[i];
    }
    printf("Ones complement: ");
    print_byte(output_byte);

    // set zeros byte
    set_byte(zeros_byte, 0x00);
    printf("Zeros byte: ");
    print_byte(zeros_byte);

    // twos complement
    int carry = 1;
    for (int i = NUM_BYTES - 1; i >= 0; i--) {
        output_byte[i] = (input_byte[i] ^ carry) & zeros_byte[i];
        carry = (output_byte[i] == 0)? 0 : 1;
    }
    printf("Twos complement: ");
    print_byte(output_byte);

    return 0;
}