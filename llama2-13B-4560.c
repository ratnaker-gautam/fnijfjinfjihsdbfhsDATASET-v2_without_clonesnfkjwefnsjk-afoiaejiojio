//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: lively
#include <stdio.h>

// Define a function to print a single shape
void print_shape(int shape) {
    switch (shape) {
        case 1:
            printf("🔴");
            break;
        case 2:
            printf("🔵");
            break;
        case 3:
            printf("🔶");
            break;
        default:
            printf("🔹");
            break;
    }
}

// Define a function to print a pattern
void print_pattern(int pattern[5]) {
    int i, j;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            switch (pattern[i * 5 + j]) {
                case 1:
                    print_shape(1);
                    break;
                case 2:
                    print_shape(2);
                    break;
                case 3:
                    print_shape(3);
                    break;
                default:
                    print_shape(4);
                    break;
            }
        }
        printf("\n");
    }
}

int main() {
    int pattern[5][5] = {
        {1, 2, 3, 4, 1},
        {2, 3, 4, 1, 2},
        {3, 4, 1, 2, 3},
        {4, 1, 2, 3, 4},
        {1, 2, 3, 4, 1}
    };

    print_pattern(pattern);

    return 0;
}