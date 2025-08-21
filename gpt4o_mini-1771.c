//GPT-4o-mini DATASET v1.0 Category: Game ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void intro();
void dreamSequence();
void exitDream();
void wakeUp();

char input[100];

int main() {
    intro();
    dreamSequence();
    return 0;
}

void intro() {
    printf("Welcome to the Surreal Adventure!\n");
    printf("You find yourself in a peculiar dream.\n");
    printf("Your choices will determine your path.\n");
    printf("Press Enter to dive deeper into the dream...\n");
    fgets(input, sizeof(input), stdin);
}

void dreamSequence() {
    printf("\nYou are standing in a foggy meadow. In front of you, there are option holes.\n");
    printf("One hole leads to a whimsical forest, another to the edge of a cosmic chasm.\n");
    printf("Do you want to enter the 'forest' or approach the 'chasm'? ");

    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline

    if (strcmp(input, "forest") == 0) {
        forest();
    } else if (strcmp(input, "chasm") == 0) {
        chasm();
    } else {
        printf("That doesn't seem to lead anywhere...\n");
        dreamSequence(); // Recursive to re-ask
    }
}

void forest() {
    printf("\nAs you enter the forest, trees whisper secrets.\n");
    printf("You find a glimmering path illuminated by mysterious lights.\n");
    printf("Would you like to 'follow' the path or 'explore' the trees? ");

    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline

    if (strcmp(input, "follow") == 0) {
        printf("\nThe path leads you to a lake that reflects the stars above.\n");
        lake();
    } else if (strcmp(input, "explore") == 0) {
        printf("\nThe trees begin to sway and transport you to another realm.\n");
        dreamSequence(); // Recursive to choose again
    } else {
        printf("Strangely, nothing happens...\n");
        forest(); // Recursive to re-ask
    }
}

void lake() {
    printf("\nYou stand mesmerized by the lake, it calls out to you...\n");
    printf("Do you want to 'jump' into the lake or 'sit' by its edge? ");

    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline

    if (strcmp(input, "jump") == 0) {
        printf("\nYou leap into the lake and find yourself swimming among stars.\n");
        wakeUp();
    } else if (strcmp(input, "sit") == 0) {
        printf("\nYou sit and relax, drifting deeper into tranquility...\n");
        dreamSequence(); // Recursive to choose again
    } else {
        printf("You just stare into the water...\n");
        lake(); // Recursive to re-ask
    }
}

void chasm() {
    printf("\nThe chasm hums with an eerie energy.\n");
    printf("A bridge of light appears. Do you want to 'cross' it or 'retreat'? ");

    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline

    if (strcmp(input, "cross") == 0) {
        printf("\nYou brave the bridge and reach the other side.\n");
        exploreMystery();
    } else if (strcmp(input, "retreat") == 0) {
        printf("\nYou step back, falling into a void of uncertainty...\n");
        dreamSequence(); // Recursive to choose again
    } else {
        printf("Nothing occurs... You are in limbo.\n");
        chasm(); // Recursive to re-ask
    }
}

void exploreMystery() {
    printf("\nOn the other side, you find a colorful door.\n");
    printf("Do you wish to 'open' it or 'knock'? ");

    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline

    if (strcmp(input, "open") == 0) {
        printf("\nYou discover a universe within, filled with possibilities.\n");
        exitDream();
    } else if (strcmp(input, "knock") == 0) {
        printf("\nThe door swings open, revealing a mirror of your past.\n");
        wakeUp();
    } else {
        printf("It seems the door doesn't want to budge...\n");
        exploreMystery(); // Recursive to re-ask
    }
}

void exitDream() {
    printf("\nYou chose to step through the door and wake up as the dream shatters.\n");
    printf("Congratulations! You navigate the surreal adventure successfully!\n");
}

void wakeUp() {
    printf("\nYou find yourself back in your room, but something feels different...\n");
    printf("Perhaps it was all just a dream...\n");
    exit(0);
}