//GPT-4o-mini DATASET v1.0 Category: Dice Roller ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_DICE 10
#define MAX_SIDES 20

typedef struct {
    int num_dice;
    int num_sides;
} Dice;

// Function prototypes
void display_welcome_message();
int roll_dice(Dice dice);
void display_roll_result(int result, Dice dice);
void parse_user_input(char *input, Dice *dice);
void clear_screen();

int main() {
    char user_input[50];
    Dice dice;
    int roll_result;

    clear_screen();
    display_welcome_message();

    // Initialize random number generator
    srand(time(NULL));

    // Main loop for rolling dice
    while (1) {
        printf("\nEnter the number of dice and sides (format: NdS, e.g. 2d6), or 'exit' to leave:\n> ");
        fgets(user_input, sizeof(user_input), stdin);
        
        // Removing newline character
        user_input[strcspn(user_input, "\n")] = 0;

        // Exit condition
        if (strcmp(user_input, "exit") == 0) {
            printf("Thank you for using the Futuristic Dice Roller. Goodbye!\n");
            break;
        }

        // Parse user input
        parse_user_input(user_input, &dice);
        if (dice.num_dice > 0 && dice.num_sides > 0) {
            roll_result = roll_dice(dice);
            display_roll_result(roll_result, dice);
        } else {
            printf("Invalid input format. Please try again.\n");
        }
    }

    return 0;
}

void display_welcome_message() {
    printf("====================================\n");
    printf("       Welcome to the Futuristic    \n");
    printf("           Dice Roller 3000        \n");
    printf("====================================\n");
    printf("Roll your dice in the format NdS (e.g., 2d6)!\n");
    printf("Type 'exit' to quit the program.\n");
}

int roll_dice(Dice dice) {
    int total = 0;
    printf("Rolling %d dice with %d sides...\n", dice.num_dice, dice.num_sides);

    for (int i = 0; i < dice.num_dice; i++) {
        int result = (rand() % dice.num_sides) + 1;
        printf("Die %d: %d\n", i + 1, result);
        total += result;
    }

    return total;
}

void display_roll_result(int result, Dice dice) {
    printf("Total result of rolling %d dice with %d sides: %d\n", 
           dice.num_dice, dice.num_sides, result);
}

void parse_user_input(char *input, Dice *dice) {
    int n, s;
    char *d_part = strtok(input, "d");
    
    if (d_part != NULL) {
        n = atoi(d_part);
        char *s_part = strtok(NULL, "d");
        
        if (s_part != NULL) {
            s = atoi(s_part);
            if (n > 0 && s > 0 && n <= MAX_DICE && s <= MAX_SIDES) {
                dice->num_dice = n;
                dice->num_sides = s;
            } else {
                dice->num_dice = 0;
                dice->num_sides = 0;
            }
        } else {
            dice->num_dice = 0;
            dice->num_sides = 0;
        }
    } else {
        dice->num_dice = 0;
        dice->num_sides = 0;
    }
}

void clear_screen() {
    // Clear the console screen (for Linux)
    printf("\033[H\033[J");
}