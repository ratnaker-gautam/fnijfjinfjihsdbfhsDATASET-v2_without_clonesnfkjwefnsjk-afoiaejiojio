//GPT-4o-mini DATASET v1.0 Category: Dice Roller ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROLLS 100
#define DICE_FACES 6

void print_rolls(int rolls[], int count) {
    printf("You've rolled:\n");
    for(int i = 0; i < count; i++) {
        printf("Roll %2d: %d\n", i + 1, rolls[i]);
    }
    printf("\n");
}

void roll_dice(int rolls[], int *count) {
    int roll;
    char choice;
    while(*count < MAX_ROLLS) {
        roll = (rand() % DICE_FACES) + 1;
        rolls[*count] = roll;
        (*count)++;
        
        printf("You rolled a %d! Roll again? (y/n): ", roll);
        choice = getchar();
        while(getchar() != '\n'); // clear the input buffer
        if (choice != 'y') {
            break;
        }
    }
}

void display_instructions() {
    printf("Welcome to the Dice Roller!\n");
    printf("You can roll a six-sided die. ");
    printf("You can choose to roll as many times as you like, up to %d rolls.\n", MAX_ROLLS);
    printf("Type 'y' to roll again, or 'n' to exit the program.\n");
}

int main() {
    int rolls[MAX_ROLLS];
    int roll_count = 0;

    // Seed the random number generator
    srand(time(NULL));

    display_instructions();
    
    roll_dice(rolls, &roll_count);
    
    if(roll_count > 0) {
        print_rolls(rolls, roll_count);
    } else {
        printf("No rolls were made.\n");
    }
    
    return 0;
}