//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void clear_screen() {
    // Clear the screen for better readability
    printf("\033[H\033[J");
}

void pause() {
    // Pause the game and wait for user input
    printf("Press Enter to continue...");
    while(getchar() != '\n');
}

void welcome_message() {
    clear_screen();
    printf("=====================================\n");
    printf("      Welcome to the Enchanted     \n");
    printf("        Forest Adventure Game       \n");
    printf("=====================================\n");
    printf("In this game, your choices shape the story!\n");
    printf("Prepare yourself for a journey full of magic!\n");
    pause();
}

void choice_one() {
    clear_screen();
    printf("You find yourself at the entrance of a dark, enchanted forest.\n");
    printf("Do you want to enter the forest (1) or walk away (2)?\n");
  
    int choice;
    scanf("%d", &choice);
    
    if (choice == 1) {
        choice_two();
    } else {
        printf("You walk away from the adventure. Game Over! \n");
    }
}

void choice_two() {
    clear_screen();
    printf("As you enter the forest, you hear a rustling sound.\n");
    printf("You see two paths ahead: a narrow path to the left and a wider path to the right.\n");
    printf("Which path do you choose? (1) Left or (2) Right?\n");
  
    int choice;
    scanf("%d", &choice);
    
    if (choice == 1) {
        choice_three();
    } else {
        choice_four();
    }
}

void choice_three() {
    clear_screen();
    printf("You take the narrow path and soon find a beautiful fairy.\n");
    printf("She offers you a magical item! Do you accept (1) or refuse (2)?\n");
  
    int choice;
    scanf("%d", &choice);
    
    if (choice == 1) {
        printf("You've received a magical amulet that grants you protection!\n");
        printf("You continue deeper into the forest with courage!\n");
        pause();
        end_game();
    } else {
        printf("You politely decline and continue on your way.\n");
        end_game();
    }
}

void choice_four() {
    clear_screen();
    printf("You take the wide path and stumble into a den of mischievous goblins!\n");
    printf("They challenge you to a riddle for safe passage!\n");
    printf("Solve the riddle: What has keys but can't open locks?\n");
  
    char answer[50];
    scanf(" %[^\n]", answer);
    
    if (strcmp(answer, "piano") == 0) {
        printf("Correct! The goblins let you pass safely. You've won!\n");
        pause();
        end_game();
    } else {
        printf("Wrong answer! The goblins play a trick on you, and you lose.\n");
        pause();
        end_game();
    }
}

void end_game() {
    clear_screen();
    printf("Thank you for playing the Enchanted Forest Adventure!\n");
    printf("Do you want to play again? (1) Yes or (2) No?\n");
  
    int choice;
    scanf("%d", &choice);
    
    if (choice == 1) {
        welcome_message();
        choice_one();
    } else {
        printf("Goodbye, brave adventurer! Until next time!\n");
    }
}

int main() {
    welcome_message();
    choice_one();
    
    return 0;
}