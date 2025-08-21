//GPT-4o-mini DATASET v1.0 Category: Dice Roller ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DICE 10
#define MAX_SIDES 20

void display_help() {
    printf("Welcome to the Grand C Dice Roller!\n");
    printf("Instructions:\n");
    printf("Use the format: <number of dice>d<number of sides>\n");
    printf("Example: 2d6 will roll 2 six-sided dice.\n");
    printf("Enter 'exit' to quit the program.\n");
}

void roll_dice(int num_dice, int num_sides) {
    int total_roll = 0;
    printf("You rolled:");
    
    // Roll the dice
    for (int i = 1; i <= num_dice; ++i) {
        int roll = (rand() % num_sides) + 1;
        total_roll += roll;
        printf(" [Die %d: %d]", i, roll);
    }
    
    // Display the total
    printf("\nTotal Roll: %d\n", total_roll);
}

int parse_input(char *input, int *num_dice, int *num_sides) {
    char *token = strtok(input, "d");
    if (token == NULL) return 0;

    *num_dice = atoi(token);
    token = strtok(NULL, "d");
    if (token == NULL) return 0;

    *num_sides = atoi(token);
    
    return 1;
}

int main() {
    char input[100];
    int num_dice, num_sides;

    // Seed the random number generator
    srand(time(NULL));
    display_help();

    while (1) {
        printf("Enter roll command: ");
        fgets(input, sizeof(input), stdin);
        
        // Remove newline character
        input[strcspn(input, "\n")] = 0;

        // Allow user to exit
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the C Dice Roller. Goodbye!\n");
            break;
        }
        
        // Parse the input string
        if (parse_input(input, &num_dice, &num_sides) && num_dice > 0 && num_dice <= MAX_DICE && num_sides > 0 && num_sides <= MAX_SIDES) {
            roll_dice(num_dice, num_sides);
        } else {
            printf("Invalid input. Please try again.\n");
        }
    }

    return 0;
}