//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 50

void intro();
void hallway();
void kitchen();
void livingRoom();
void attic();
void basement();
void forkInRoad();
void gameOver();

int main() {
    intro();
    hallway();
    return 0;
}

void intro() {
    printf("Welcome to the Haunted House Adventure!\n");
    printf("You are about to enter a spooky mansion filled with mysteries.\n");
    printf("Be cautious and choose wisely.\n");
    printf("Press Enter to continue...");
    getchar();
}

void hallway() {
    char input[MAX_INPUT];

    printf("\nYou find yourself in a long, dark hallway.\n");
    printf("There are doors to your left and right, and a staircase leading up.\n");
    printf("Which way do you want to go? (left/right/up): ");
    fgets(input, MAX_INPUT, stdin);
    
    if (strncmp(input, "left", 4) == 0) {
        kitchen();
    } else if (strncmp(input, "right", 5) == 0) {
        livingRoom();
    } else if (strncmp(input, "up", 2) == 0) {
        attic();
    } else {
        printf("Invalid choice. The ghosts get you!\n");
        gameOver();
    }
}

void kitchen() {
    char input[MAX_INPUT];
    
    printf("\nYou step into a creepy kitchen. It smells like old food.\n");
    printf("There's a door to the basement and a window to the outside.\n");
    printf("Do you want to go to the (basement) or (window)? ");
    fgets(input, MAX_INPUT, stdin);
    
    if (strncmp(input, "basement", 8) == 0) {
        basement();
    } else if (strncmp(input, "window", 6) == 0) {
        printf("You try to escape through the window, but it's locked! How unfortunate...\n");
        gameOver();
    } else {
        printf("Invalid choice. The spirits capture you!\n");
        gameOver();
    }
}

void livingRoom() {
    char input[MAX_INPUT];
    
    printf("\nYou enter a dusty living room filled with old furniture.\n");
    printf("There’s a fireplace and a large rug in the center.\n");
    printf("Do you want to inspect the (fireplace) or check under the (rug)? ");
    fgets(input, MAX_INPUT, stdin);
    
    if (strncmp(input, "fireplace", 9) == 0) {
        printf("As you inspect the fireplace, you find an old diary. You may have uncovered secrets!\n");
        printf("You win! Thanks for playing!\n");
        exit(0);
    } else if (strncmp(input, "rug", 3) == 0) {
        printf("You lift the rug and find a trapdoor! It's a dark unknown.\n");
        printf("Do you want to go down? (yes/no): ");
        fgets(input, MAX_INPUT, stdin);
        
        if (strncmp(input, "yes", 3) == 0) {
            printf("You descend into darkness, never to be seen again...\n");
            gameOver();
        } else {
            printf("You decide not to go down. Wise choice, I guess...\n");
            hallway();
        }
    } else {
        printf("Invalid choice. The ghosts consume your soul!\n");
        gameOver();
    }
}

void attic() {
    char input[MAX_INPUT];

    printf("\nYou climb up to the attic. It's dark and cobwebs are everywhere.\n");
    printf("There’s an old chest in the corner.\n");
    printf("Do you want to open the (chest) or go back (down)? ");
    fgets(input, MAX_INPUT, stdin);

    if (strncmp(input, "chest", 5) == 0) {
        printf("Inside the chest, you find a treasure! You are rich!\n");
        printf("You win! Thanks for playing!\n");
        exit(0);
    } else if (strncmp(input, "down", 4) == 0) {
        hallway();
    } else {
        printf("Invalid choice. And then... you vanish into thin air!\n");
        gameOver();
    }
}

void basement() {
    char input[MAX_INPUT];

    printf("\nYou creep down into the damp, dark basement.\n");
    printf("There's an ominous sound coming from the shadows.\n");
    printf("Do you want to (investigate) or flee (back up)? ");
    fgets(input, MAX_INPUT, stdin);
    
    if (strncmp(input, "investigate", 12) == 0) {
        printf("A ghost appears! You’ve been caught!\n");
        gameOver();
    } else if (strncmp(input, "back", 4) == 0) {
        hallway();
    } else {
        printf("You hesitate and fall into a pit!\n");
        gameOver();
    }
}

void gameOver() {
    printf("Game Over! Better luck next time!\n");
    exit(0);
}