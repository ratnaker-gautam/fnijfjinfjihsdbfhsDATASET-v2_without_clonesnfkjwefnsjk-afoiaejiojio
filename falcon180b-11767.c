//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int num1, num2;

    // Generate two random integers between 0 and 255
    num1 = rand() % 256;
    num2 = rand() % 256;

    // Display the binary representation of the numbers
    printf("Binary representation of %d: ", num1);
    for (int i = 7; i >= 0; i--) {
        if (num1 & (1 << i)) {
            printf("1");
        } else {
            printf("0");
        }
    }
    printf("\n");

    printf("Binary representation of %d: ", num2);
    for (int i = 7; i >= 0; i--) {
        if (num2 & (1 << i)) {
            printf("1");
        } else {
            printf("0");
        }
    }
    printf("\n");

    // Perform bitwise AND operation
    printf("Bitwise AND: %d\n", num1 & num2);

    // Perform bitwise OR operation
    printf("Bitwise OR: %d\n", num1 | num2);

    // Perform bitwise XOR operation
    printf("Bitwise XOR: %d\n", num1 ^ num2);

    // Perform bitwise NOT operation
    printf("Bitwise NOT of %d: %d\n", num1, ~num1);

    // Perform bitwise left shift operation
    printf("Bitwise left shift of %d by 2: %d\n", num1, num1 << 2);

    // Perform bitwise right shift operation
    printf("Bitwise right shift of %d by 2: %d\n", num1, num1 >> 2);

    return 0;
}