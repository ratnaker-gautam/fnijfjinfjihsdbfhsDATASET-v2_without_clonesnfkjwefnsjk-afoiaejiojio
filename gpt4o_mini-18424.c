//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: medieval
#include <stdio.h>

// A tale of two knights and their magical swords.
// They wield the power of bitwise operations to vanquish their foes.

typedef struct {
    int power;      // A reflection of the knight's might
    int agility;    // The swift movement of the knight
    int wisdom;     // The learned skills of the knight
    int honor;      // The virtue of the knight
} Knight;

// Function to combine power of two knights using AND operation
int combine_power_and(Knight knight1, Knight knight2) {
    return knight1.power & knight2.power;
}

// Function to combine powers with OR operation, signifying unison of strength
int combine_power_or(Knight knight1, Knight knight2) {
    return knight1.power | knight2.power;
}

// Function to display the characteristics of a knight
void display_knight(Knight knight) {
    printf("Knight's Power: %d\n", knight.power);
    printf("Knight's Agility: %d\n", knight.agility);
    printf("Knight's Wisdom: %d\n", knight.wisdom);
    printf("Knight's Honor: %d\n\n", knight.honor);
}

// Function to battle with bitwise XOR representing rivalry
int battle_knights(Knight knight1, Knight knight2) {
    return knight1.power ^ knight2.power;
}

// Function to shift knight's strength for training
int train_knight(Knight knight) {
    return knight.power << 1;  // Training doubles power
}

// Function to train agility by shifting right (emphasis on quickness)
int train_agility(Knight knight) {
    return knight.agility >> 1; // Training reduces agility
}

// The journey of knights
void knight_journey() {
    // Two brave knights from the realm
    Knight knight_a = {15, 10, 8, 20};
    Knight knight_b = {12, 14, 7, 25};

    printf("The Knights of the Realm\n");
    printf("Gathered to discuss their powers:\n\n");

    display_knight(knight_a);
    display_knight(knight_b);

    // The great alliance - combining power
    int united_power_and = combine_power_and(knight_a, knight_b);
    printf("Combined Power (AND): %d\n\n", united_power_and);

    // Union in battle
    int united_power_or = combine_power_or(knight_a, knight_b);
    printf("Combined Power (OR): %d\n\n", united_power_or);

    // Engaging in a battle
    int rival_power = battle_knights(knight_a, knight_b);
    printf("Rival Power after battle (XOR): %d\n\n", rival_power);

    // Training to grow stronger
    printf("Training Knight A to increase power...\n");
    knight_a.power = train_knight(knight_a);
    printf("New Power of Knight A: %d\n\n", knight_a.power);

    // Training Knight B's agility
    printf("Training Knight B to become quicker...\n");
    knight_b.agility = train_agility(knight_b);
    printf("New Agility of Knight B: %d\n\n", knight_b.agility);

    // Final rendezvous showcasing their updated power and agility
    printf("Final Display after training:\n");
    display_knight(knight_a);
    display_knight(knight_b);
}

int main() {
    knight_journey(); // Call the knights' journey
    return 0; // The grand conclusion of the tale
}