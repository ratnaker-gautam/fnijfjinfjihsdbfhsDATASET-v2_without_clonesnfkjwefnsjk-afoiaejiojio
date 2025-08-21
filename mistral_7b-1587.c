//MISTRAL-7B DATASET v1.0 Category: Bitwise operations ; Style: inquisitive
#include <stdio.h>
#include <stdint.h>

typedef uint32_t my_int;

void swap(my_int* a, my_int* b) {
    my_int temp = *a;
    *a = *b;
    *b = temp;
}

void print_binary(my_int number) {
    printf("Number %d in binary is : ", number);
    int i = 31;

    while (i >= 0) {
        printf("%d", (number >> i) & 1);
        i--;
    }

    printf("\n");
}

void perform_bitwise_operations(my_int num1, my_int num2) {
    my_int result;

    printf("Bitwise AND : ");
    print_binary(num1);
    print_binary(num2);
    result = num1 & num2;
    print_binary(result);
    printf(" = %d\n", result);

    printf("Bitwise OR : ");
    print_binary(num1);
    print_binary(num2);
    result = num1 | num2;
    print_binary(result);
    printf(" = %d\n", result);

    printf("Bitwise XOR : ");
    print_binary(num1);
    print_binary(num2);
    result = num1 ^ num2;
    print_binary(result);
    printf(" = %d\n", result);

    printf("Bitwise NOT : ");
    print_binary(num1);
    result = ~num1;
    print_binary(result);
    printf(" = %d\n", result);

    printf("Left Shift : ");
    print_binary(num1);
    int shift_amount = 2;
    result = num1 << shift_amount;
    print_binary(result);
    printf(" = %d\n", result);

    printf("Right Shift : ");
    print_binary(num1);
    result = num1 >> shift_amount;
    print_binary(result);
    printf(" = %d\n", result);
}

int main() {
    my_int num1 = 0x00000011, num2 = 0x00000010;

    print_binary(num1);
    print_binary(num2);
    printf("\n");

    printf("Before Swapping :\n");
    printf("num1 = %d, num2 = %d\n", num1, num2);

    swap(&num1, &num2);

    printf("After Swapping :\n");
    printf("num1 = %d, num2 = %d\n", num1, num2);

    printf("\n");

    perform_bitwise_operations(num1, num2);

    return 0;
}