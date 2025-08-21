//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

// Watson's suspects
#define SUSPECT_A 0b10000000
#define SUSPECT_B 0b01000000
#define SUSPECT_C 0b00100000
#define SUSPECT_D 0b00010000
#define SUSPECT_E 0b00001000
#define SUSPECT_F 0b00000100
#define SUSPECT_G 0b00000010
#define SUSPECT_H 0b00000001

// Bitwise operations
#define AND &
#define OR  |
#define XOR ^
#define NOT ~

// Sherlock's deductions
#define DEDUCED_SUSPECTS (SUSPECT_A | SUSPECT_B | SUSPECT_C)
#define DEDUCED_WEAPON    (SUSPECT_D | SUSPECT_E | SUSPECT_F)
#define DEDUCED_LOCATION  (SUSPECT_G | SUSPECT_H)

// Main function
int main() {
    // Welcome message
    printf("Welcome to 221B Baker Street, my dear Watson!\n");
    printf("I have assembled a list of suspects and their potential motives.\n");
    printf("Using your keen intellect, you must deduce the culprit and their weapon of choice.\n");

    // Suspect profiles
    printf("\n**Suspects:**\n");
    printf("Suspect A: The butler, known for his punctuality.\n");
    printf("Suspect B: The maid, known for her cleaning prowess.\n");
    printf("Suspect C: The cook, known for his culinary skills.\n");
    printf("Suspect D: The gardener, known for his love of exotic plants.\n");
    printf("Suspect E: The tutor, known for his sharp mind.\n");
    printf("Suspect F: The doctor, known for his medical knowledge.\n");
    printf("Suspect G: The artist, known for his creative flair.\n");
    printf("Suspect H: The musician, known for her soothing melodies.\n");

    // Suspect motives
    printf("\n**Potential Motives:**\n");
    printf("A: Revenge for unpaid wages.\n");
    printf("B: Jealousy of the master's affections.\n");
    printf("C: Theft of valuable heirlooms.\n");
    printf("D: Poisoning of the master's plants.\n");
    printf("E: Manipulation of the master's mind.\n");
    printf("F: Misdiagnosis of the master's illness.\n");
    printf("G: Destruction of the master's artwork.\n");
    printf("H: Distraction to cover up another crime.\n");

    // Input
    int suspects, weapon;
    printf("\nEnter the bitwise representation of the suspected individuals (e.g., 0b10101): ");
    scanf("%d", &suspects);
    printf("Enter the bitwise representation of the suspected weapon (e.g., 0b1010): ");
    scanf("%d", &weapon);

    // Deduce the crime
    int deduced_suspects = suspects AND DEDUCED_SUSPECTS;
    int deduced_weapon = weapon AND DEDUCED_WEAPON;
    int deduced_location = (suspects XOR weapon) AND DEDUCED_LOCATION;

    // Output the deductions
    printf("\n**Deductions:**\n");
    printf("The suspected individuals are: ");
    print_suspects(deduced_suspects);
    printf("The suspected weapon is: ");
    print_weapon(deduced_weapon);
    printf("The suspected location is: ");
    print_location(deduced_location);

    // Farewell message
    printf("\nWell done, Watson! Your deductions have solved the case.\n");
    printf("Now, let us return to our comfortable chairs and enjoy a pipe of tobacco.\n");

    return 0;
}

// Print the deduced suspects
void print_suspects(int suspects) {
    if (suspects & SUSPECT_A) printf("Suspect A, ");
    if (suspects & SUSPECT_B) printf("Suspect B, ");
    if (suspects & SUSPECT_C) printf("Suspect C, ");
    if (suspects & SUSPECT_D) printf("Suspect D, ");
    if (suspects & SUSPECT_E) printf("Suspect E, ");
    if (suspects & SUSPECT_F) printf("Suspect F, ");
    if (suspects & SUSPECT_G) printf("Suspect G, ");
    if (suspects & SUSPECT_H) printf("Suspect H");
}

// Print the deduced weapon
void print_weapon(int weapon) {
    if (weapon & SUSPECT_D) printf("Poison, ");
    if (weapon & SUSPECT_E) printf("Mind control, ");
    if (weapon & SUSPECT_F) printf("Misdiagnosis, ");
    if (weapon & SUSPECT_G) printf("Art destruction, ");
    if (weapon & SUSPECT_H) printf("Distraction");
}

// Print the deduced location
void print_location(int location) {
    if (location & SUSPECT_G) printf("The art studio, ");
    if (location & SUSPECT_H) printf("The music room");
}