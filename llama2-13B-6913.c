//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void main() {
    // Declare our hero, a brave knight named Sir Cursor
    int sir_cursor = 0;

    // Set up the kingdom of Codinglandia
    char kingdom[100];
    gets(kingdom); // Ask the user for the kingdom's name

    // Create a dragon to protect the kingdom
    int dragon = 5;

    // Print a message to the user
    printf("Welcome to the kingdom of %s, Sir Cursor!", kingdom);

    // Ask the user to enter their name
    char name[50];
    gets(name);

    // Print a funny message if the user enters "Sir Cursor"
    if (strcmp(name, "Sir Cursor") == 0) {
        printf("Haha, you must be a true knight! +5 bonus points! \n");
    }

    // Ask the user to enter their quest
    char quest[100];
    gets(quest);

    // Print a funny message if the user enters "Find the Holy Grail"
    if (strcmp(quest, "Find the Holy Grail") == 0) {
        printf("Oh no, that's a tough one! Better brush up on your sword-fighting skills... \n");
    }

    // Print a funny message if the user enters "Bring me a unicorn"
    if (strcmp(quest, "Bring me a unicorn") == 0) {
        printf("Uh, I don't think unicorns exist in Codinglandia... maybe try a different quest? \n");
    }

    // Print a funny message if the user enters "Kill the dragon"
    if (strcmp(quest, "Kill the dragon") == 0) {
        printf("Oh ho ho! You want to kill the dragon, huh? Well, I hope you've been practicing your sword-fighting skills... \n");
    }

    // Print a funny message if the user enters "Take a selfie with the dragon"
    if (strcmp(quest, "Take a selfie with the dragon") == 0) {
        printf("Uh, I don't think the dragon will pose for a selfie... maybe try a different quest? \n");
    }

    // Print a funny message if the user enters "Find the hidden treasure"
    if (strcmp(quest, "Find the hidden treasure") == 0) {
        printf("Ooh, that's a tough one! You'll need to solve a riddle to find the treasure... \n");
    }

    // Print a funny message if the user enters "Solve this riddle: What has keys but can't open locks?"
    if (strcmp(quest, "Solve this riddle: What has keys but can't open locks?") == 0) {
        printf("Haha, you must be a true knight! The answer is a keyboard! +5 bonus points! \n");
    }

    // Print a funny message if the user enters "I give up"
    if (strcmp(quest, "I give up") == 0) {
        printf("Oh no, poor Sir Cursor! Better luck next time... or maybe just stick to coding? \n");
    }

    return 0;
}