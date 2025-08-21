//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: medieval
#include <stdio.h>

// In a time where knights fought dragons and sorcerers wielded magical powers,
// our brave hero, Sir Bitwise, the champion of the kingdom, embarks on a journey
// to save his realm by utilizing the mystical powers of bitwise operations.

#define KNIGHT_ARMOR 0xF0 // Represents the knight's armor strength
#define SORCERER_WAND 0x0F // Represents the sorcerer’s magical power

void displayMagicBar(int magic) {
    printf("Current Magic Power: ");
    for (int i = 0; i < 8; ++i) {
        if (magic & (1 << (7 - i))) {
            printf("■"); // Full power
        } else {
            printf("□"); // Empty power
        }
    }
    printf("\n");
}

int bitwiseOR(int a, int b) {
    return a | b; // The power of two forces combined
}

int bitwiseAND(int a, int b) {
    return a & b; // Only the strength common to both
}

int bitwiseXOR(int a, int b) {
    return a ^ b; // The unique powers clashing
}

int bitwiseNOT(int a) {
    return ~a; // A transformation of self
}

void knightBattle(int armor, int wand) {
    int combinedPower;
    printf("In the battlefield...\n");
    
    combinedPower = bitwiseOR(armor, wand);
    printf("The combined strength of armor and wand: 0x%X\n", combinedPower);
    
    combinedPower = bitwiseAND(armor, wand);
    printf("The common strength of armor and wand: 0x%X\n", combinedPower);
    
    combinedPower = bitwiseXOR(armor, wand);
    printf("The unique powers clashing: 0x%X\n", combinedPower);
    
    combinedPower = bitwiseNOT(armor);
    printf("The transformation of knight’s armor: 0x%X\n", combinedPower);
    
    displayMagicBar(wand);

    // A duel of wits with a magical entity
    if ((armor & 0x01) != 0) {
        printf("Sir Bitwise observes the enemy's weak spot!\n");
        armor = armor >> 1; // Attack with lowered armor
    } else {
        printf("Sir Bitwise stands firm with full might!\n");
    }

    displayMagicBar(armor);
}

int main(void) {
    printf("Welcome to the Kingdom of Bitwise!\n");
    printf("Sir Bitwise the Knight, comes forth with his magic...\n");

    int knightArmor = KNIGHT_ARMOR; // Representing knight's armor
    int sorcererWand = SORCERER_WAND; // Representing sorcerer's wand
    
    knightBattle(knightArmor, sorcererWand);
    
    printf("The battle rages on...\n");
    printf("Sir Bitwise has successfully defended the kingdom!\n");
    return 0;
}