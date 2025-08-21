//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INPUT 100

void display_intro();
void choose_path();
void forest_scene();
void encounter_wolf();
void encounter_bandit();
void treasure_room();
void handle_choice(char *choice);

int main() {
    srand(time(NULL)); // Seed random number generator
    char input[MAX_INPUT];

    display_intro();
    choose_path();

    printf("Do you want to play again? (yes/no): ");
    fgets(input, MAX_INPUT, stdin);
    if (strncmp(input, "yes", 3) == 0) {
        main();
    } else {
        printf("Thank you for playing!\n");
    }
    return 0;
}

void display_intro() {
    printf("==============================================\n");
    printf("           Welcome to the Mysterious Forest\n");
    printf("==============================================\n");
    printf("You find yourself standing at the edge of a dark forest.\n");
    printf("Legend has it that those who enter may find treasure,\n");
    printf("or face unimaginable dangers. What will you do?\n");
    printf("==============================================\n");
}

void choose_path() {
    char input[MAX_INPUT];
    printf("You can either go left towards the haunted path\n");
    printf("or right towards the sunny glade. Which path will you choose? (left/right): ");

    fgets(input, MAX_INPUT, stdin);
    handle_choice(input);
}

void handle_choice(char *choice) {
    if (strncmp(choice, "left", 4) == 0) {
        forest_scene();
    } else if (strncmp(choice, "right", 5) == 0) {
        treasure_room();
    } else {
        printf("Invalid choice. Please choose left or right.\n");
        choose_path();
    }
}

void forest_scene() {
    char input[MAX_INPUT];
    printf("You wander deeper into the forest, the trees whispering around you.\n");
    printf("Suddenly, a wolf appears! What will you do? (fight/run): ");

    fgets(input, MAX_INPUT, stdin);
    if (strncmp(input, "fight", 5) == 0) {
        encounter_wolf();
    } else if (strncmp(input, "run", 3) == 0) {
        printf("You successfully escaped the wolf, but you are lost in the forest again.\n");
        choose_path();
    } else {
        printf("Invalid choice. You stand frozen in fear.\n");
        forest_scene();
    }
}

void encounter_wolf() {
    printf("You bravely fight the wolf! After a fierce battle, you emerge victorious.\n");
    printf("As a reward, you find a hidden stash of gold!\n");
    printf("Congratulations! You have completed your quest in the forest.\n");
}

void treasure_room() {
    char input[MAX_INPUT];
    printf("You walk into a sunlit glade and discover a sparkling treasure room!\n");
    printf("Would you like to take the treasure? (yes/no): ");

    fgets(input, MAX_INPUT, stdin);
    if (strncmp(input, "yes", 3) == 0) {
        printf("You take the treasure and live happily ever after!\n");
    } else if (strncmp(input, "no", 2) == 0) {
        printf("You decide not to take the treasure and leave the room.\n");
        choose_path();
    } else {
        printf("Invalid choice. Choose wisely.\n");
        treasure_room();
    }
}