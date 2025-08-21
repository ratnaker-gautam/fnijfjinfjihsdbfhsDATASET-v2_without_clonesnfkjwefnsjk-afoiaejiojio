//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>

// Define a structure to represent a cyberpunk character
typedef struct {
    char name[32];
    int age;
    int skill;
    int charisma;
} Cyberpunk;

// Function to create a new cyberpunk character
Cyberpunk create_cyberpunk(char* name, int age, int skill, int charisma) {
    Cyberpunk punk;
    strcpy(punk.name, name);
    punk.age = age;
    punk.skill = skill;
    punk.charisma = charisma;
    return punk;
}

// Function to print a cyberpunk character's information
void print_cyberpunk(Cyberpunk punk) {
    printf("Name: %s\n", punk.name);
    printf("Age: %d\n", punk.age);
    printf("Skill: %d\n", punk.skill);
    printf("Charisma: %d\n", punk.charisma);
}

// Function to compare two cyberpunk characters based on their skill level
int compare_skill(Cyberpunk* a, Cyberpunk* b) {
    return (*a).skill - (*b).skill;
}

// Main function
int main() {
    // Create an array of 10 cyberpunk characters
    Cyberpunk punks[10];
    
    // Initialize the characters with random values
    for (int i = 0; i < 10; i++) {
        punks[i] = create_cyberpunk("Punk ", rand() % 101, rand() % 101, rand() % 101);
    }
    
    // Sort the characters based on their skill level
    qsort(punks, 10, sizeof(Cyberpunk), compare_skill);
    
    // Print the sorted characters
    printf("Sorted by skill:\n");
    for (int i = 0; i < 10; i++) {
        print_cyberpunk(punks[i]);
    }
    
    return 0;
}