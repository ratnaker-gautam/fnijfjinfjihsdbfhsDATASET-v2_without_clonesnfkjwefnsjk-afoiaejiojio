//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INPUT 100
#define NUM_OPTIONS 4

// Function prototypes
void welcome();
void play_game();
void room1();
void room2();
void room3();
void room4();
void display_message(char *message);
int get_random_number(int min, int max);

int main() {
    welcome();
    play_game();
    return 0;
}

void welcome() {
    printf("===================================\n");
    printf("  Welcome to the Shannon Adventure  \n");
    printf("===================================\n");
    printf("You are about to embark on a thrilling text-based adventure!\n");
    printf("Each room presents challenges and choices.\n");
    printf("Choose wisely, and uncover the secrets within.\n");
    printf("===================================\n");
}

void play_game() {
    char choice[MAX_INPUT];

    printf("You enter a dimly lit hallway with doors on either side.\n");
    printf("Do you want to:\n");
    printf("1: Enter the first room\n");
    printf("2: Enter the second room\n");
    printf("3: Enter the third room\n");
    printf("4: Exit the adventure\n");
    
    while (1) {
        printf("Enter your choice (1-4): ");
        fgets(choice, MAX_INPUT, stdin);
        
        if (strcmp(choice, "1\n") == 0) {
            room1();
        } else if (strcmp(choice, "2\n") == 0) {
            room2();
        } else if (strcmp(choice, "3\n") == 0) {
            room3();
        } else if (strcmp(choice, "4\n") == 0) {
            display_message("Thank you for playing!");
            exit(0);
        } else {
            display_message("Invalid choice, please try again.");
        }
    }
}

void room1() {
    display_message("You are now in Room 1: The Library.");
    printf("Shelves are filled with ancient books.\n");
    
    char choice[MAX_INPUT];
    printf("Do you want to:\n");
    printf("1: Read a mysterious book\n");
    printf("2: Search for a hidden door\n");
    printf("3: Return to the hallway\n");
    
    while (1) {
        printf("Enter your choice (1-3): ");
        fgets(choice, MAX_INPUT, stdin);
        
        if (strcmp(choice, "1\n") == 0) {
            display_message("You find yourself transported into the world of the book!");
            // Continue the adventure...
            return;
        } else if (strcmp(choice, "2\n") == 0) {
            display_message("You discover a hidden door! It leads to Room 4.");
            room4();
            return;
        } else if (strcmp(choice, "3\n") == 0) {
            printf("Returning to the hallway...\n");
            return;
        } else {
            display_message("Invalid choice, please try again.");
        }
    }
}

void room2() {
    display_message("You entered Room 2: The Hall of Mirrors.");
    printf("Your reflection multiplies in every direction.\n");
    
    char choice[MAX_INPUT];
    printf("Do you want to:\n");
    printf("1: Explore the reflections\n");
    printf("2: Look for a way out\n");
    printf("3: Return to the hallway\n");

    while (1) {
        printf("Enter your choice (1-3): ");
        fgets(choice, MAX_INPUT, stdin);
        
        if (strcmp(choice, "1\n") == 0) {
            display_message("You discover a hidden version of yourself!");
            // Perhaps this will yield some clues...
            return;
        } else if (strcmp(choice, "2\n") == 0) {
            display_message("You find a door that leads back to the hallway.");
            return;
        } else if (strcmp(choice, "3\n") == 0) {
            printf("Returning to the hallway...\n");
            return;
        } else {
            display_message("Invalid choice, please try again.");
        }
    }
}

void room3() {
    display_message("Welcome to Room 3: The Potion Room.");
    printf("Shelves are lined with bubbling potions.\n");
    
    char choice[MAX_INPUT];
    printf("Do you want to:\n");
    printf("1: Drink a potion\n");
    printf("2: Find an ingredient\n");
    printf("3: Return to the hallway\n");

    while (1) {
        printf("Enter your choice (1-3): ");
        fgets(choice, MAX_INPUT, stdin);
        
        if (strcmp(choice, "1\n") == 0) {
            if (get_random_number(1, 10) > 5) {
                display_message("The potion grants you magical powers!");
            } else {
                display_message("The potion was a poison! You collapse...");
                exit(0);
            }
            return;
        } else if (strcmp(choice, "2\n") == 0) {
            display_message("You find a rare ingredient!");
            // This can be used later...
            return;
        } else if (strcmp(choice, "3\n") == 0) {
            printf("Returning to the hallway...\n");
            return;
        } else {
            display_message("Invalid choice, please try again.");
        }
    }
}

void room4() {
    display_message("You have entered Room 4: The Treasure Chamber.");
    printf("Gold and jewels glitter in the light.\n");
    
    char choice[MAX_INPUT];
    printf("Do you want to:\n");
    printf("1: Take some treasure\n");
    printf("2: Search for a guardian\n");
    printf("3: Return to the library\n");

    while (1) {
        printf("Enter your choice (1-3): ");
        fgets(choice, MAX_INPUT, stdin);
        
        if (strcmp(choice, "1\n") == 0) {
            display_message("You take some treasure!");
            printf("Congratulations, you've completed your adventure!\n");
            exit(0);
        } else if (strcmp(choice, "2\n") == 0) {
            display_message("A guardian appears! You must fight!");
            // Implement fight mechanics...
            return;
        } else if (strcmp(choice, "3\n") == 0) {
            printf("Returning to the Library...\n");
            room1();
            return;
        } else {
            display_message("Invalid choice, please try again.");
        }
    }
}

void display_message(char *message) {
    printf("%s\n", message);
}

int get_random_number(int min, int max) {
    srand(time(NULL));
    return (rand() % (max - min + 1)) + min;
}