//Falcon-180B DATASET v1.0 Category: Syntax parsing ; Style: medieval
#include <stdio.h>

// Define the structure of a medieval castle
typedef struct {
    char *name;
    int walls;
    int towers;
    int moat;
} Castle;

// Function to print the details of a castle
void print_castle_details(Castle castle) {
    printf("Castle Name: %s\n", castle.name);
    printf("Number of Walls: %d\n", castle.walls);
    printf("Number of Towers: %d\n", castle.towers);
    printf("Moat: %s\n", castle.moat? "Present" : "Absent");
}

// Function to create a new castle
Castle create_castle(char *name, int walls, int towers, int moat) {
    Castle castle = {name, walls, towers, moat};
    return castle;
}

// Function to attack a castle
void attack_castle(Castle *castle, int damage) {
    castle->walls -= damage;
    if (castle->walls <= 0) {
        printf("The walls of %s have been breached!\n", castle->name);
    }
}

// Function to siege a castle
void siege_castle(Castle *castle, int duration) {
    printf("Siege of %s begins...\n", castle->name);
    for (int i = 0; i < duration; i++) {
        attack_castle(castle, 10);
        printf("Day %d: %s walls hold strong.\n", i + 1, castle->name);
    }
    printf("Siege of %s ends.\n", castle->name);
}

int main() {
    // Create a new castle
    Castle my_castle = create_castle("My Castle", 100, 4, 1);

    // Print the details of the castle
    print_castle_details(my_castle);

    // Attack the castle
    attack_castle(&my_castle, 50);
    print_castle_details(my_castle);

    // Siege the castle
    siege_castle(&my_castle, 7);

    return 0;
}