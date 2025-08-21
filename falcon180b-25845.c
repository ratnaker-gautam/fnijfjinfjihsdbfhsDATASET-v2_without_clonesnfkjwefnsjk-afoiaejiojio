//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

// Define the structure of a knight
typedef struct {
    char name[50];
    int age;
    int strength;
    int honor;
} Knight;

// Function to initialize a knight
void init_knight(Knight* knight) {
    strcpy(knight->name, "Sir Unknown");
    knight->age = 25;
    knight->strength = 10;
    knight->honor = 0;
}

// Function to display a knight's information
void display_knight(Knight knight) {
    printf("Name: %s\n", knight.name);
    printf("Age: %d\n", knight.age);
    printf("Strength: %d\n", knight.strength);
    printf("Honor: %d\n", knight.honor);
}

// Function to increase a knight's strength
void train_knight(Knight* knight) {
    knight->strength++;
}

// Function to increase a knight's honor
void honor_knight(Knight* knight) {
    knight->honor++;
}

// Function to joust two knights
void joust(Knight knight1, Knight knight2) {
    if (knight1.strength > knight2.strength) {
        printf("%s has defeated %s in a joust!\n", knight1.name, knight2.name);
        honor_knight(&knight1);
    } else if (knight2.strength > knight1.strength) {
        printf("%s has defeated %s in a joust!\n", knight2.name, knight1.name);
        honor_knight(&knight2);
    } else {
        printf("The joust between %s and %s was a tie.\n", knight1.name, knight2.name);
    }
}

int main() {
    // Initialize two knights
    Knight knight1, knight2;
    init_knight(&knight1);
    init_knight(&knight2);

    // Train the knights
    train_knight(&knight1);
    train_knight(&knight1);
    train_knight(&knight2);

    // Display the knights' information
    printf("Knights before jousting:\n");
    display_knight(knight1);
    display_knight(knight2);

    // Joust the knights
    joust(knight1, knight2);

    // Display the knights' information again
    printf("\nKnights after jousting:\n");
    display_knight(knight1);
    display_knight(knight2);

    return 0;
}