//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void display_intro();
void hallway();
void kitchen();
void attic();
void graveyard();
void random_event();
void clear_screen();

int main() {
    srand(time(NULL));
    char choice;

    display_intro();

    while (1) {
        printf("You stand at the entrance of a haunted house.\n");
        printf("What would you like to do?\n");
        printf("1. Enter the hallway\n");
        printf("2. Go to the kitchen\n");
        printf("3. Check out the attic\n");
        printf("4. Explore the graveyard\n");
        printf("q. Quit the game\n");
        
        choice = getchar();
        getchar(); // Consume newline character

        clear_screen();

        switch (choice) {
            case '1':
                hallway();
                break;
            case '2':
                kitchen();
                break;
            case '3':
                attic();
                break;
            case '4':
                graveyard();
                break;
            case 'q':
                printf("Thanks for playing! Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again!\n");
                break;
        }
    }

    return 0;
}

void display_intro() {
    printf("Welcome to the Haunted House Simulator!\n");
    printf("Prepare yourself for a frightful adventure...\n");
    printf("Press Enter to continue...\n");
    getchar(); // Waiting for user to proceed
    clear_screen();
}

void hallway() {
    printf("You step into the dark hallway.\n");
    random_event();
}

void kitchen() {
    printf("You've entered the kitchen. The smell of rotten food fills the air.\n");
    random_event();
}

void attic() {
    printf("In the attic, you find old furniture covered in dust and a strange noise coming from the corner.\n");
    random_event();
}

void graveyard() {
    printf("You've arrived at a gloomy graveyard, tombstones scattered all around.\n");
    random_event();
}

void random_event() {
    int event = rand() % 3; // Three possible events
    switch (event) {
        case 0:
            printf("You hear faint whispers around you. It sends chills down your spine!\n\n");
            break;
        case 1:
            printf("A ghostly figure appears before you, floating in the air!\n");
            printf("You freeze in fear, but it simply vanishes...\n\n");
            break;
        case 2:
            printf("A loud bang echoes through the area, making you jump.\n");
            printf("You decide to run back!\n\n");
            break;
    }
}

void clear_screen() {
    printf("\033[H\033[J"); // ANSI escape code to clear the screen
}