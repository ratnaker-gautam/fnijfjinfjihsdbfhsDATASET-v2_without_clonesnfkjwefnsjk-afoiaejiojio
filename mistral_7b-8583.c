//MISTRAL-7B DATASET v1.0 Category: Bitwise operations ; Style: mathematical
#include <stdio.h>
#include <stdint.h>

typedef struct {
    uint32_t a;
    uint32_t b;
    uint32_t result;
} BitwiseOperands;

void print_binary(uint32_t value) {
    for (int i = 31; i >= 0; i--) {
        printf("%u", (value >> i) & 1);
    }
    printf("\n");
}

void perform_bitwise_operations(BitwiseOperands* operands) {
    operands->result = operands->a & operands->b;
    print_binary(operands->a);
    print_binary(operands->b);
    print_binary(operands->result);
    printf(" AND\n");

    operands->result = operands->a | operands->b;
    print_binary(operands->a);
    print_binary(operands->b);
    print_binary(operands->result);
    printf(" OR \n");

    operands->result = operands->a ^ operands->b;
    print_binary(operands->a);
    print_binary(operands->b);
    print_binary(operands->result);
    printf(" XOR\n");

    operands->a = ~operands->a;
    operands->b = ~operands->b;
    operands->result = ~operands->result;

    print_binary(operands->a);
    print_binary(operands->b);
    print_binary(operands->result);
    printf(" NOT\n");

    operands->a = operands->a << 1;
    operands->b = operands->b >> 1;
    operands->result = operands->a >> 1 | operands->b << 31;

    print_binary(operands->a);
    print_binary(operands->b);
    print_binary(operands->result);
    printf(" Left Shift & Right Shift\n");
}

int main() {
    BitwiseOperands operands = {.a = 0b11110111, .b = 0b01111011};
    perform_bitwise_operations(&operands);
    return 0;
}