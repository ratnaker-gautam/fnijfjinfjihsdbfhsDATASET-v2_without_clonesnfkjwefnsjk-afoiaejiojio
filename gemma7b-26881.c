//Gemma-7B DATASET v1.0 Category: Dice Roller ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>

int main() {
    int roll_number, total_sum = 0, current_number = 0, is_rolled = 0;
    char symbol;

    // Create a loop to simulate rolling the dice
    while (!is_rolled) {
        // Generate a random number between 1 and 6
        roll_number = rand() % 6 + 1;

        // Update the current number and total sum
        current_number = roll_number;
        total_sum += current_number;

        // Print the symbol for the roll
        switch (roll_number) {
            case 1:
                symbol = 'A';
                break;
            case 2:
                symbol = 'B';
                break;
            case 3:
                symbol = 'C';
                break;
            case 4:
                symbol = 'D';
                break;
            case 5:
                symbol = 'E';
                break;
            case 6:
                symbol = 'F';
                break;
        }

        // Print the roll number and symbol
        printf("You rolled a %d, which is represented by the symbol %c.\n", current_number, symbol);

        // Check if the player has rolled a 6 to end the game
        if (current_number == 6) {
            is_rolled = 1;
        }
    }

    // Print the total sum of the rolls
    printf("Your total sum is %d.\n", total_sum);

    return 0;
}