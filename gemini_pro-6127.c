//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: decentralized
#include <stdio.h>

// Predefined bitwise operators
#define SET_BIT(n, pos)      (n | (1<<pos))
#define UNSET_BIT(n, pos)    (n & ~(1<<pos))
#define TOGGLE_BIT(n, pos)   (n ^ (1<<pos))
#define GET_BIT(n, pos)      ((n & (1<<pos)) >> pos)

// Custom bitwise operations
// Rotates the bits of a given number 'n' by 'amount'
unsigned int rotate_right(unsigned int n, unsigned int amount) {
    return (n >> amount) | (n << (32 - amount));
}

// Shifts the bits of a given number 'n' by 'amount'
unsigned int shift_left(unsigned int n, unsigned int amount) {
    return n << amount;
}

// Shifts the bits of a given number 'n' by 'amount'
unsigned int shift_right(unsigned int n, unsigned int amount) {
    return n >> amount;
}

// Mirror the bits of a given number 'n'
unsigned int mirror_bits(unsigned int n) {
    unsigned int reversed = 0;
    for (int i = 0; i < 32; i++) {
        reversed = (reversed << 1) | (n & 1);
        n >>= 1;
    }
    return reversed;
}

// Count the number of set bits in a given number 'n'
unsigned int count_set_bits(unsigned int n) {
    unsigned int count = 0;
    while (n) {
        count += n & 1;
        n >>= 1;
    }
    return count;
}

// Extract the 'length' least significant bits from a given number 'n'
unsigned int extract_bits(unsigned int n, unsigned int length) {
    return n & ((1 << length) - 1);
}

int main() {
    unsigned int n, result;
    int operation;

    printf("Enter an integer: ");
    scanf("%u", &n);

    printf("Select an operation:\n");
    printf("1. Set bit\n");
    printf("2. Unset bit\n");
    printf("3. Toggle bit\n");
    printf("4. Get bit\n");
    printf("5. Rotate right\n");
    printf("6. Shift left\n");
    printf("7. Shift right\n");
    printf("8. Mirror bits\n");
    printf("9. Count set bits\n");
    printf("10. Extract bits\n");
    scanf("%d", &operation);

    switch (operation) {
        case 1:
            int pos;
            printf("Enter the bit position to set: ");
            scanf("%d", &pos);
            result = SET_BIT(n, pos);
            break;
        case 2:
            printf("Enter the bit position to unset: ");
            scanf("%d", &pos);
            result = UNSET_BIT(n, pos);
            break;
        case 3:
            printf("Enter the bit position to toggle: ");
            scanf("%d", &pos);
            result = TOGGLE_BIT(n, pos);
            break;
        case 4:
            printf("Enter the bit position to get: ");
            scanf("%d", &pos);
            result = GET_BIT(n, pos);
            break;
        case 5:
            int amount;
            printf("Enter the amount to rotate right: ");
            scanf("%d", &amount);
            result = rotate_right(n, amount);
            break;
        case 6:
            printf("Enter the amount to shift left: ");
            scanf("%d", &amount);
            result = shift_left(n, amount);
            break;
        case 7:
            printf("Enter the amount to shift right: ");
            scanf("%d", &amount);
            result = shift_right(n, amount);
            break;
        case 8:
            result = mirror_bits(n);
            break;
        case 9:
            result = count_set_bits(n);
            break;
        case 10:
            int length;
            printf("Enter the number of bits to extract: ");
            scanf("%d", &length);
            result = extract_bits(n, length);
            break;
        default:
            printf("Invalid operation selected.\n");
            return 1;
    }

    printf("Result: %u\n", result);
    return 0;
}