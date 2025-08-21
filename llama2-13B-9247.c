//LLAMA2-13B DATASET v1.0 Category: Bitwise operations ; Style: protected
#include <stdio.h>
#include <stdint.h>

#define MAX_BITS 32

// Structure to represent a bitset
typedef struct {
    uint32_t bits[MAX_BITS];
} bitset_t;

// Function to set a bit
void set_bit(bitset_t *bs, uint32_t index) {
    bs->bits[index/32] |= (1 << (index%32));
}

// Function to clear a bit
void clear_bit(bitset_t *bs, uint32_t index) {
    bs->bits[index/32] &= ~(1 << (index%32));
}

// Function to check if a bit is set
int is_set(bitset_t *bs, uint32_t index) {
    return (bs->bits[index/32] & (1 << (index%32))) != 0;
}

// Function to flip a bit
void flip_bit(bitset_t *bs, uint32_t index) {
    bs->bits[index/32] ^= (1 << (index%32));
}

int main() {
    bitset_t bs;

    // Initialize the bitset with all bits cleared
    memset(bs.bits, 0, sizeof(bs.bits));

    // Set some bits
    set_bit(&bs, 1);
    set_bit(&bs, 2);
    set_bit(&bs, 4);
    set_bit(&bs, 8);
    set_bit(&bs, 16);

    // Check if some bits are set
    if (is_set(&bs, 1)) {
        printf("Bit 1 is set\n");
    }
    if (is_set(&bs, 2)) {
        printf("Bit 2 is set\n");
    }
    if (is_set(&bs, 4)) {
        printf("Bit 4 is set\n");
    }
    if (is_set(&bs, 8)) {
        printf("Bit 8 is set\n");
    }
    if (is_set(&bs, 16)) {
        printf("Bit 16 is set\n");
    }

    // Clear some bits
    clear_bit(&bs, 1);
    clear_bit(&bs, 2);
    clear_bit(&bs, 4);
    clear_bit(&bs, 8);
    clear_bit(&bs, 16);

    // Check if some bits are cleared
    if (!is_set(&bs, 1)) {
        printf("Bit 1 is cleared\n");
    }
    if (!is_set(&bs, 2)) {
        printf("Bit 2 is cleared\n");
    }
    if (!is_set(&bs, 4)) {
        printf("Bit 4 is cleared\n");
    }
    if (!is_set(&bs, 8)) {
        printf("Bit 8 is cleared\n");
    }
    if (!is_set(&bs, 16)) {
        printf("Bit 16 is cleared\n");
    }

    // Flip some bits
    flip_bit(&bs, 1);
    flip_bit(&bs, 2);
    flip_bit(&bs, 4);
    flip_bit(&bs, 8);
    flip_bit(&bs, 16);

    // Check if some bits are flipped
    if (is_set(&bs, 1)) {
        printf("Bit 1 is flipped\n");
    }
    if (is_set(&bs, 2)) {
        printf("Bit 2 is flipped\n");
    }
    if (is_set(&bs, 4)) {
        printf("Bit 4 is flipped\n");
    }
    if (is_set(&bs, 8)) {
        printf("Bit 8 is flipped\n");
    }
    if (is_set(&bs, 16)) {
        printf("Bit 16 is flipped\n");
    }

    return 0;
}