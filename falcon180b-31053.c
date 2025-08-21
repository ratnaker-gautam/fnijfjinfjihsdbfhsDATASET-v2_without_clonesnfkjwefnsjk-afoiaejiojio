//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

// Define a function to print the binary representation of a number
void print_binary(unsigned int num) {
    int i = 0;
    while (num > 0) {
        printf("%d", num & 1);
        num >>= 1;
        i++;
        if (i == 8) {
            printf("\n");
            i = 0;
        }
    }
}

int main() {
    // Define some variables to play with
    unsigned int var1 = 0b11110000;
    unsigned int var2 = 0b10101010;
    unsigned int var3 = 0b00001111;

    // Perform some bitwise operations
    unsigned int result1 = var1 & var2;
    unsigned int result2 = var1 | var2;
    unsigned int result3 = var1 ^ var2;
    unsigned int result4 = var1 << 2;
    unsigned int result5 = var1 >> 2;

    // Print the results in binary
    printf("var1 = ");
    print_binary(var1);
    printf("\n");
    printf("var2 = ");
    print_binary(var2);
    printf("\n");
    printf("var3 = ");
    print_binary(var3);
    printf("\n");
    printf("result1 = ");
    print_binary(result1);
    printf("\n");
    printf("result2 = ");
    print_binary(result2);
    printf("\n");
    printf("result3 = ");
    print_binary(result3);
    printf("\n");
    printf("result4 = ");
    print_binary(result4);
    printf("\n");
    printf("result5 = ");
    print_binary(result5);
    printf("\n");

    return 0;
}