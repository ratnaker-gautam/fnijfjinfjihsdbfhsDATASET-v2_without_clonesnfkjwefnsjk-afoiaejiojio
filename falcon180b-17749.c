//Falcon-180B DATASET v1.0 Category: Text-Based Adventure Game ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Game variables
int health = 100;
int hunger = 100;
int thirst = 100;
int energy = 100;
int money = 100;
int location = 0;
int choice;

// Game functions
void start() {
    printf("Welcome to the Text-Based Adventure Game!\n");
    printf("You find yourself in a small village.\n");
    printf("What would you like to do?\n");
    printf("1. Explore\n");
    printf("2. Rest\n");
    printf("3. Eat\n");
    printf("4. Drink\n");
    printf("5. Work\n");
    scanf("%d", &choice);
    system("clear");
    switch(choice) {
        case 1:
            location = 1;
            explore();
            break;
        case 2:
            location = 2;
            rest();
            break;
        case 3:
            location = 3;
            eat();
            break;
        case 4:
            location = 4;
            drink();
            break;
        case 5:
            location = 5;
            work();
            break;
        default:
            printf("Invalid choice.\n");
            start();
            break;
    }
}

void explore() {
    printf("You explore the village.\n");
    printf("You find a hidden treasure!\n");
    money += 50;
}

void rest() {
    printf("You rest for a while.\n");
    energy += 25;
}

void eat() {
    printf("You find a delicious meal.\n");
    hunger = 0;
}

void drink() {
    printf("You find a refreshing drink.\n");
    thirst = 0;
}

void work() {
    printf("You find a job and earn some money.\n");
    money += 25;
}

int main() {
    srand(time(0));
    start();
    return 0;
}