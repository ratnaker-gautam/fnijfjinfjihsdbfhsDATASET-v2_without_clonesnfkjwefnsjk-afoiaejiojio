//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: funny
#include <stdio.h>
#include <stdlib.h>

// Let's create a humorous adventure in the land of Bitlandia!
void printBinary(int n) {
    for (int i = 31; i >= 0; i--) {
        printf("%d", (n >> i) & 1);
    }
    printf("\n");
}

void explainBitwiseOperators() {
    printf("Welcome to Bitlandia! Here we will uncover the secrets of bitwise operations!\n");
    printf("It's like working for a crazy wizard named Bitwise, who loves numbers but only in binary form!\n");
    printf("Let's meet our operations:\n");
    printf("1. AND (\&): Only makes a '1' if both bits are '1'! It's like saying, 'You can only enter if both you and your friend have the golden key.'\n");
    printf("2. OR (|): Makes a '1' if at least one bit is '1'! It's like saying, 'Anyone with a key can enter!' Pretty inclusive, eh?\n");
    printf("3. XOR (^): Gives a '1' if bits are different! It’s like your friend saying, 'I will only share my fries if you don’t want any of mine!'\n");
    printf("4. NOT (~): Flips all the bits! It’s like playing hide and seek where all numbers are pretending to be the opposite!\n");
    printf("5. Left Shift (<<): Makes it double the fun! Just a little move to the left and poof! You've got a big number!\n");
    printf("6. Right Shift (>>): A right move that divides everything by 2! It's like saying, 'Okay, I need some space!'\n\n");
}

int main() {
    explainBitwiseOperators();

    int a = 29; // 00000000000000000000000000011101
    int b = 15; // 00000000000000000000000000001111

    printf("Let's check two brave knights in Bitlandia: Knight %d and Knight %d!\n", a, b);
    
    printf("Knight %d in binary: ", a);
    printBinary(a);
    printf("Knight %d in binary: ", b);
    printBinary(b);

    // AND operation
    int and_result = a & b;
    printf("Two knights using the AND magic (a & b) would look like: ");
    printBinary(and_result);

    // OR operation
    int or_result = a | b;
    printf("With the OR spell, they share their powers (a | b): ");
    printBinary(or_result);

    // XOR operation
    int xor_result = a ^ b;
    printf("Using the XOR confusion trick (a ^ b): ");
    printBinary(xor_result);

    // NOT operation
    int not_a = ~a;
    printf("Knight %d suddenly turned evil using NOT magic (~a): ", a);
    printBinary(not_a);

    int not_b = ~b;
    printf("Knight %d also turned evil using NOT magic (~b): ", b);
    printBinary(not_b);

    // Left Shift operation
    int left_shift = a << 2; // 29 becomes 116
    printf("Knight %d decided to double up his power by shifting left (a << 2): ", a);
    printBinary(left_shift);

    // Right Shift operation
    int right_shift = a >> 2; // 29 becomes 7
    printf("Knight %d got a bit shy and shifted right (a >> 2): ", a);
    printBinary(right_shift);

    // Let's create a battle scene
    printf("\n--- The Epic Battle of Bitlandia Begins! ---\n");
    
    if (and_result == 0) {
        printf("The knights with AND power: 'We couldn't save anyone!'\n");
    } else {
        printf("The knights with AND power unite to conquer their foes!\n");
    }
    
    if (or_result > 20) {
        printf("The knights with OR power: 'We've opened the gates to an army!'\n");
    } else {
        printf("The knights with OR power: 'Just a few friends came along...'\n");
    }
    
    if (xor_result != 0) {
        printf("The knights with XOR power: 'We've thrown a party with unexpected guests!'\n");
    } else {
        printf("The knights with XOR power: 'Where did everyone go?'\n");
    }

    // The aftermath
    printf("\n--- The Lesson Learned ---\n");
    printf("In Bitlandia, be wary of tricky magic! It’s a wild realm where numbers rule and the mystical forces of bits collide!\n");

    return 0;
}