//LLAMA2-13B DATASET v1.0 Category: Bitwise operations ; Style: medieval
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define BITS_PER_WORD 32
#define WORDS_PER_BYTE 4

#define BIT_IS_SET(word, bit) (word & (1 << bit))
#define BIT_IS_CLEAR(word, bit) (!(word & (1 << bit)))
#define BIT_SET(word, bit) (word |= (1 << bit))
#define BIT_CLEAR(word, bit) (word &= ~(1 << bit))

// Define a structure to represent a knight's armor
struct armor {
    uint32_t head: 1;
    uint32_t body: 1;
    uint32_t left_arm: 1;
    uint32_t right_arm: 1;
    uint32_t left_leg: 1;
    uint32_t right_leg: 1;
};

// Define a function to check if a knight's armor is valid
int is_valid_armor(struct armor armor) {
    return BIT_IS_SET(armor.head, 0) && BIT_IS_SET(armor.body, 0) &&
           BIT_IS_SET(armor.left_arm, 0) && BIT_IS_SET(armor.right_arm, 0) &&
           BIT_IS_SET(armor.left_leg, 0) && BIT_IS_SET(armor.right_leg, 0);
}

// Define a function to set a knight's armor to a given value
void set_armor(struct armor *armor, uint32_t value) {
    armor->head = value & 1;
    armor->body = (value >> 1) & 1;
    armor->left_arm = (value >> 2) & 1;
    armor->right_arm = (value >> 3) & 1;
    armor->left_leg = (value >> 4) & 1;
    armor->right_leg = (value >> 5) & 1;
}

// Define a function to print a knight's armor
void print_armor(struct armor armor) {
    printf("Head: %c, Body: %c, Left Arm: %c, Right Arm: %c, Left Leg: %c, Right Leg: %c\n",
           (armor.head ? 'Y' : 'N'), (armor.body ? 'Y' : 'N'),
           (armor.left_arm ? 'Y' : 'N'), (armor.right_arm ? 'Y' : 'N'),
           (armor.left_leg ? 'Y' : 'N'), (armor.right_leg ? 'Y' : 'N'));
}

int main() {
    struct armor armor;
    uint32_t value;

    // Initialize armor to all clear
    memset(&armor, 0, sizeof(armor));

    // Set armor to a given value
    value = 0b11000000;
    set_armor(&armor, value);

    // Check if armor is valid
    if (!is_valid_armor(armor)) {
        printf("Invalid armor\n");
        return 1;
    }

    // Print armor
    print_armor(armor);

    return 0;
}