//MISTRAL-7B DATASET v1.0 Category: Bitwise operations ; Style: automated
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int num;
    void (*shift_left)(int *, int);
    void (*shift_right)(int *, int);
    void (*toggle_bits)(int *);
    void (*clear_bits)(int *, int);
    void (*set_bits)(int *, int);
} BitwiseOps;

void shift_left(int *num, int shift) {
    *num = (*num << shift) | (*num & 0x3F >> (32 - shift));
}

void shift_right(int *num, int shift) {
    *num = (*num >> shift) | (*num << (32 - shift) & 0xFFFFFF00);
}

void toggle_bits(int *num) {
    *num = *num ^ (*num - 1);
}

void clear_bits(int *num, int mask) {
    *num &= ~mask;
}

void set_bits(int *num, int mask) {
    *num |= mask;
}

void apply_bitwise_ops(int *arr, BitwiseOps ops) {
    int i;
    for (i = 0; i < 10; i++) {
        ops.shift_left(&arr[i], 1);
        ops.shift_right(&arr[i], 2);
        ops.toggle_bits(&arr[i]);
        ops.clear_bits(&arr[i], 0xAA55);
        ops.set_bits(&arr[i], 0xF0);
    }
}

int main() {
    int arr[10] = {0};
    BitwiseOps ops = {0};
    ops.shift_left = shift_left;
    ops.shift_right = shift_right;
    ops.toggle_bits = toggle_bits;
    ops.clear_bits = clear_bits;
    ops.set_bits = set_bits;

    apply_bitwise_ops(arr, ops);

    int i;
    for (i = 0; i < 10; i++) {
        printf("%d ", arr[i]);
    }

    printf("\n");

    return 0;
}