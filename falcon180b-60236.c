//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define BIT_COUNT 32
#define BIT_MASK 0x7FFFFFFF
#define BIT_SHIFT 31

typedef struct {
    unsigned int bits[BIT_COUNT];
    int size;
} BitArray;

/* Initializes a new bit array with the given size */
void bit_array_init(BitArray *array, int size) {
    array->size = size;
    for (int i = 0; i < BIT_COUNT; i++) {
        array->bits[i] = 0;
    }
}

/* Sets the bit at the given index to 1 */
void bit_array_set(BitArray *array, int index) {
    array->bits[index >> BIT_SHIFT] |= (1 << (index & BIT_MASK));
}

/* Clears the bit at the given index to 0 */
void bit_array_clear(BitArray *array, int index) {
    array->bits[index >> BIT_SHIFT] &= ~(1 << (index & BIT_MASK));
}

/* Returns the value of the bit at the given index (0 or 1) */
int bit_array_get(BitArray *array, int index) {
    return ((array->bits[index >> BIT_SHIFT] & (1 << (index & BIT_MASK)))!= 0);
}

/* Prints the contents of the bit array */
void bit_array_print(BitArray *array) {
    for (int i = 0; i < BIT_COUNT; i++) {
        for (int j = 0; j < BIT_COUNT; j++) {
            printf("%d", ((array->bits[i] >> j) & 1));
        }
        printf("\n");
    }
}

int main() {
    BitArray array;
    bit_array_init(&array, 10);
    bit_array_set(&array, 0);
    bit_array_set(&array, 2);
    bit_array_set(&array, 7);
    bit_array_clear(&array, 1);
    bit_array_clear(&array, 3);
    bit_array_clear(&array, 9);
    bit_array_print(&array);
    return 0;
}