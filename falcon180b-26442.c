//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: protected
#include <stdio.h>

#define SIZE 10

int main() {
    int array[SIZE] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    int i, j, k, n;
    int sum = 0;

    printf("Bitwise operations example:\n");

    /* Bitwise AND operation with 0 */
    for (i = 0; i < SIZE; i++) {
        printf("%d AND 0 = %d\n", array[i], array[i] & 0);
    }

    /* Bitwise AND operation with 1 */
    for (i = 0; i < SIZE; i++) {
        printf("%d AND 1 = %d\n", array[i], array[i] & 1);
    }

    /* Bitwise OR operation with 0 */
    for (i = 0; i < SIZE; i++) {
        printf("%d OR 0 = %d\n", array[i], array[i] | 0);
    }

    /* Bitwise OR operation with 1 */
    for (i = 0; i < SIZE; i++) {
        printf("%d OR 1 = %d\n", array[i], array[i] | 1);
    }

    /* Bitwise XOR operation with 0 */
    for (i = 0; i < SIZE; i++) {
        printf("%d XOR 0 = %d\n", array[i], array[i] ^ 0);
    }

    /* Bitwise XOR operation with 1 */
    for (i = 0; i < SIZE; i++) {
        printf("%d XOR 1 = %d\n", array[i], array[i] ^ 1);
    }

    /* Bitwise NOT operation */
    for (i = 0; i < SIZE; i++) {
        printf("%d NOT = %d\n", array[i], ~array[i]);
    }

    /* Bitwise shift operations */
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < 8; j++) {
            printf("%d << %d = %d\n", array[i], j, array[i] << j);
        }
        for (j = 0; j < 8; j++) {
            printf("%d >> %d = %d\n", array[i], j, array[i] >> j);
        }
    }

    /* Check if the sum of all elements in the array is equal to 45 */
    sum = 0;
    for (i = 0; i < SIZE; i++) {
        sum += array[i];
    }
    printf("Sum of all elements in the array: %d\n", sum);

    return 0;
}