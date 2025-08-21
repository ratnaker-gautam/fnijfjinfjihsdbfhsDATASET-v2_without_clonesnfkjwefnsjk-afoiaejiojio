//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void intro();
void forest();
void cave();
void river();
void treasure();
void ending();

int main() {
    intro();
    return 0;
}

void intro() {
    char choice[10];
    
    printf("Welcome to the Adventure Game!\n");
    printf("You find yourself in a dark forest.\n");
    printf("Do you want to venture deeper into the forest? (yes/no): ");
    fgets(choice, sizeof(choice), stdin);
    choice[strcspn(choice, "\n")] = '\0'; // Remove newline character

    if (strcmp(choice, "yes") == 0) {
        forest();
    } else {
        printf("You chose to stay where you are. Game over.\n");
    }
}

void forest() {
    char choice[10];
    
    printf("You are deeper in the forest now. You see a cave and a river.\n");
    printf("Do you want to go to the cave or the river? (cave/river): ");
    fgets(choice, sizeof(choice), stdin);
    choice[strcspn(choice, "\n")] = '\0';

    if (strcmp(choice, "cave") == 0) {
        cave();
    } else if (strcmp(choice, "river") == 0) {
        river();
    } else {
        printf("That's not a valid choice. Please try again.\n");
        forest();
    }
}

void cave() {
    char choice[10];
    
    printf("You enter the cave and it's dark. You feel something shiny.\n");
    printf("Do you want to investigate the shiny object? (yes/no): ");
    fgets(choice, sizeof(choice), stdin);
    choice[strcspn(choice, "\n")] = '\0';

    if (strcmp(choice, "yes") == 0) {
        treasure();
    } else {
        printf("You leave the cave feeling unsure. Back to the forest.\n");
        forest();
    }
}

void river() {
    char choice[10];
    
    printf("You arrive at a beautiful river with crystal clear water.\n");
    printf("Do you want to swim or fish? (swim/fish): ");
    fgets(choice, sizeof(choice), stdin);
    choice[strcspn(choice, "\n")] = '\0';

    if (strcmp(choice, "swim") == 0) {
        printf("You enjoy a refreshing swim!\n");
        ending();
    } else if (strcmp(choice, "fish") == 0) {
        printf("You catch a big fish! What a great meal!\n");
        ending();
    } else {
        printf("That's not a valid choice. Please try again.\n");
        river();
    }
}

void treasure() {
    printf("You found a treasure chest full of gold!\n");
    ending();
}

void ending() {
    char choice[10];
    
    printf("What would you like to do next? (continue/go home): ");
    fgets(choice, sizeof(choice), stdin);
    choice[strcspn(choice, "\n")] = '\0';

    if (strcmp(choice, "continue") == 0) {
        printf("Your adventure continues forever, filled with endless opportunities!\n");
    } else if (strcmp(choice, "go home") == 0) {
        printf("You head home, rich and happy. The adventure ends here.\n");
    } else {
        printf("That's not a valid choice. Please try again.\n");
        ending();
    }
}