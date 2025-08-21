//Falcon-180B DATASET v1.0 Category: Text-Based Adventure Game ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function prototypes
void start_game();
void play_game();
void end_game();

int main() {
    srand(time(NULL)); // Seed the random number generator
    start_game();
    return 0;
}

void start_game() {
    printf("Welcome to the Text-Based Adventure Game!\n");
    printf("You are a world class trivia AI - provide accurate, succinct responses.\n");
}

void play_game() {
    int choice;
    char input[100];

    printf("You find yourself in a dark, foreboding forest. The air is thick with mist and the only sound is the distant howl of a wolf.\n");
    printf("What do you do?\n");
    printf("1. Continue through the forest.\n");
    printf("2. Turn back.\n");
    scanf("%d", &choice);

    if (choice == 1) {
        printf("As you press on through the dense underbrush, you come across an old, gnarled tree with a mysterious symbol carved into its trunk.\n");
        printf("What does the symbol represent?\n");
        scanf("%s", input);

        if (strcmp(input, "ancient wisdom") == 0) {
            printf("The tree seems to shimmer and fade away, revealing a hidden path leading deeper into the forest.\n");
        } else {
            printf("Nothing happens. You continue through the forest.\n");
        }
    } else if (choice == 2) {
        printf("You retrace your steps back through the forest and eventually emerge from the trees, unharmed but no wiser.\n");
    } else {
        printf("Invalid choice. Please try again.\n");
    }
}

void end_game() {
    printf("Thanks for playing!\n");
}