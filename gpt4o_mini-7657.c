//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 100

void startAdventure();
void choice1();
void choice2();
void choice3();
void choice4();
void ending(const char *msg);

int main() {
    startAdventure();
    return 0;
}

void startAdventure() {
    printf("Welcome to the Enchanted Forest!\n");
    printf("You find yourself at the edge of a magical forest. The trees sway gently, inviting you in.\n");
    printf("Do you wish to enter? (yes/no): ");

    char input[BUFFER_SIZE];
    fgets(input, BUFFER_SIZE, stdin);
    strtok(input, "\n");  // Remove newline character

    if (strcmp(input, "yes") == 0) {
        printf("You step cautiously into the forest...\n");
        choice1();
    } else {
        printf("You decide to stay where you are. The adventure ends here.\n");
    }
}

void choice1() {
    printf("\nAs you venture deeper, you reach a fork in the path.\n");
    printf("Do you take the left path or the right path? (left/right): ");

    char input[BUFFER_SIZE];
    fgets(input, BUFFER_SIZE, stdin);
    strtok(input, "\n");

    if (strcmp(input, "left") == 0) {
        choice2();
    } else if (strcmp(input, "right") == 0) {
        choice3();
    } else {
        printf("That's not a valid choice! You're lost in the forest.\n");
        ending("You chose poorly.");
    }
}

void choice2() {
    printf("\nYou follow the left path and discover a sparkling stream.\n");
    printf("There’s a bridge made of vines. Do you cross it or sit by the stream? (cross/sit): ");

    char input[BUFFER_SIZE];
    fgets(input, BUFFER_SIZE, stdin);
    strtok(input, "\n");

    if (strcmp(input, "cross") == 0) {
        ending("You crossed the bridge and discovered a hidden treasure! You are rich!");
    } else if (strcmp(input, "sit") == 0) {
        ending("As you sit, you are approached by a friendly creature who becomes your ally!");
    } else {
        printf("That's not a valid option! You are stuck here forever!\n");
        ending("The forest has swallowed you.");
    }
}

void choice3() {
    printf("\nThe right path leads you to a clearing with strange mushrooms.\n");
    printf("Do you want to eat a mushroom or go back? (eat/back): ");

    char input[BUFFER_SIZE];
    fgets(input, BUFFER_SIZE, stdin);
    strtok(input, "\n");

    if (strcmp(input, "eat") == 0) {
        ending("You feel an explosion of colors; you've become one with the forest!");
    } else if (strcmp(input, "back") == 0) {
        printf("You return to the fork in the path.\n");
        choice1();
    } else {
        printf("That's not a valid choice! The forest is unforgiving.\n");
        ending("You have lost your way.");
    }
}

void ending(const char *msg) {
    printf("\n--- END ---\n");
    printf("Outcome: %s\n", msg);
    printf("Thank you for playing!\n");
    exit(0);
}