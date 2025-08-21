//MISTRAL-7B DATASET v1.0 Category: Dice Roller ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIDES 100
#define MIN_SIDES 1
#define ERROR_MESSAGE_LENGTH 100

void die_check(int sides) {
    if (sides < MIN_SIDES || sides > MAX_SIDES) {
        char error_message[ERROR_MESSAGE_LENGTH];
        sprintf(error_message, "Error: Invalid number of sides for dice. Expected between %d and %d, got %d.\n", MIN_SIDES, MAX_SIDES, sides);
        fprintf(stderr, "%s", error_message);
        exit(EXIT_FAILURE);
    }
}

void roll_dice(int *result, int sides) {
    int random_number;

    die_check(sides);

    random_number = rand() % sides + 1;
    *result = random_number;
}

int main(void) {
    int user_input, dice_result;
    int sides;
    char user_input_string[10];

    srand(time(NULL));

    for (;;) {
        printf("Enter the number of sides for the dice (or type 'exit' to quit): ");
        fgets(user_input_string, sizeof(user_input_string), stdin);

        user_input = atoi(user_input_string);

        if (strcmp(user_input_string, "exit\n") == 0) {
            break;
        }

        sides = user_input;
        roll_dice(&dice_result, sides);

        printf("You rolled a %d on a %d sided dice.\n", dice_result, sides);
    }

    return EXIT_SUCCESS;
}