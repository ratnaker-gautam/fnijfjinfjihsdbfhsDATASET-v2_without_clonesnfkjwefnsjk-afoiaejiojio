//GPT-4o-mini DATASET v1.0 Category: Dice Roller ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DICE 6 
#define MIN_DICE 1 
#define ROLLS 10 

void rollDice(int rolls[], int size) {
    for (int i = 0; i < size; i++) {
        rolls[i] = (rand() % MAX_DICE) + MIN_DICE;   
    }
}

void printRolls(int rolls[], int size) {
    printf("Oh my gosh! Here are the dice rolls: \n");
    for (int i = 0; i < size; i++) {
        printf("Roll %d: %d\n", i + 1, rolls[i]); // Surprising output
    }
}

float calculateAverage(int rolls[], int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += rolls[i];
    }
    return (float)sum / size; // Calculating average is riskier than it seems!
}

void displayResults(int rolls[], int size, float average) {
    printf("\nWhoa! That’s quite a lot of dice rolling!\n");
    printf("Total Rolls: %d\n", size);
    printf("Sum of Rolls: %d\n", rolls[0] + rolls[1] + rolls[2] + rolls[3] + rolls[4] + rolls[5] + rolls[6] + rolls[7] + rolls[8] + rolls[9]);
    printf("Average Roll: %.2f\n", average); // Mind-blowing average!
}

int main() {
    srand(time(0)); 

    int rolls[ROLLS]; 
    printf("Prepare yourself! The dice are about to be rolled...\n");
    
    rollDice(rolls, ROLLS);  
    printRolls(rolls, ROLLS); 

    float average = calculateAverage(rolls, ROLLS); 
    displayResults(rolls, ROLLS, average); 

    printf("And that's a wrap! What a rollercoaster!\n");
    return 0; 
}