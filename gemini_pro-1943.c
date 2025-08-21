//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    // Initialize variables
    int a = 10;
    int b = 20;
    float c = 30.5;
    float d = 40.75;

    // Arithmetic operations
    int sum = a + b;
    int difference = b - a;
    int product = a * b;
    float quotient = c / d;
    int remainder = b % a;

    // Increment and decrement operators
    a++;
    b--;

    // Compound assignment operators
    c += 10;
    d -= 5;

    // Relational and logical operators
    int is_equal = (a == b);
    int is_not_equal = (a != b);
    int is_greater = (a > b);
    int is_less = (a < b);
    int is_greater_or_equal = (a >= b);
    int is_less_or_equal = (a <= b);

    // Conditional statements
    if (a > 0) {
        printf("a is positive\n");
    } else if (a == 0) {
        printf("a is zero\n");
    } else {
        printf("a is negative\n");
    }

    // Loop statements
    for (int i = 0; i < 10; i++) {
        printf("%d\n", i);
    }

    while (a > 0) {
        a--;
    }

    do {
        b++;
    } while (b < 10);

    // Arrays
    int arr[5] = {1, 2, 3, 4, 5};
    for (int i = 0; i < 5; i++) {
        printf("%d\n", arr[i]);
    }

    // Functions
    int max(int a, int b) {
        if (a > b) {
            return a;
        } else {
            return b;
        }
    }

    int max_value = max(a, b);

    // Pointers
    int *ptr = &a;
    printf("The value of a is %d\n", *ptr);

    // Structures
    struct point {
        int x;
        int y;
    };

    struct point p1 = {0, 0};
    p1.x = 10;
    p1.y = 20;

    // Unions
    union data {
        int i;
        float f;
        char c;
    };

    union data u1;
    u1.i = 10;

    // Type casting
    int x = (int) c;
    float y = (float) a;

    // Bitwise operators
    int and_result = a & b;
    int or_result = a | b;
    int xor_result = a ^ b;
    int not_result = ~a;

    // Shift operators
    int left_shift_result = a << 2;
    int right_shift_result = a >> 2;

    return 0;
}