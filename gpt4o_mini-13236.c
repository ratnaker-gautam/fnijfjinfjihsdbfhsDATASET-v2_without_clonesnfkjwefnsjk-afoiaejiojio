//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void start_game();
void forest_path();
void encounter_goblin();
void cave_exploration();
void treasure_room();
void dragon_encounter();
void credits();

int main() {
    start_game();
    return 0;
}

void start_game() {
    printf("==================================================\n");
    printf("            Welcome to the Forest Adventure!      \n");
    printf("==================================================\n");
    printf("You awaken in a mysterious forest filled with ancient trees and strange sounds.\n");
    printf("Will you brave the unknown and explore? (yes/no): ");
    
    char choice[4];
    scanf("%3s", choice);
    if(strcmp(choice, "yes") == 0) {
        forest_path();
    } else {
        printf("You decided to stay put. The mystery of the forest remains unsolved...\n");
        credits();
    }
}

void forest_path() {
    printf("You begin your journey down a narrow path surrounded by towering trees.\n");
    printf("Suddenly, you notice two different trails: one leads deeper into the woods, the other towards rocky hills.\n");
    printf("Which path will you choose? (forest/hills): ");
    
    char path[10];
    scanf("%9s", path);
    if(strcmp(path, "forest") == 0) {
        encounter_goblin();
    } else if(strcmp(path, "hills") == 0) {
        cave_exploration();
    } else {
        printf("Invalid choice! Please choose either 'forest' or 'hills'.\n");
        forest_path();
    }
}

void encounter_goblin() {
    printf("As you wander deeper into the forest, you stumble upon a goblin!\n");
    printf("The goblin looks menacing and demands you pay a toll to pass. Do you fight or pay? (fight/pay): ");
    
    char action[6];
    scanf("%5s", action);
    if(strcmp(action, "fight") == 0) {
        printf("You bravely confront the goblin and after a fierce battle, you defeat it!\n");
        printf("You can now continue your journey to the treasure!\n");
        treasure_room();
    } else if(strcmp(action, "pay") == 0) {
        printf("You decide to pay the goblin with some of your supplies. The goblin lets you pass unharmed.\n");
        treasure_room();
    } else {
        printf("Invalid choice! Please choose 'fight' or 'pay'.\n");
        encounter_goblin();
    }
}

void cave_exploration() {
    printf("You carefully climb the rocky hills and find a cave entrance shrouded in shadows.\n");
    printf("Do you wish to enter the cave? (yes/no): ");
    
    char enter[4];
    scanf("%3s", enter);
    if(strcmp(enter, "yes") == 0) {
        printf("Inside the cave, you discover glittering jewels and ancient artifacts!\n");
        dragon_encounter();
    } else {
        printf("You decide it's best not to enter the cave. Your adventure comes to a halt...\n");
        credits();
    }
}

void treasure_room() {
    printf("You've discovered a hidden room filled with treasures beyond your wildest dreams!\n");
    printf("As you gather the treasures, you hear a loud roar behind you. A dragon has awoken!\n");
    dragon_encounter();
}

void dragon_encounter() {
    printf("The dragon looks furious! Do you want to fight it or try to negotiate? (fight/negotiate): ");
    
    char choice[10];
    scanf("%9s", choice);
    if(strcmp(choice, "fight") == 0) {
        printf("You fight valiantly, but the dragon is too powerful. You have been defeated!\n");
        credits();
    } else if(strcmp(choice, "negotiate") == 0) {
        printf("You bravely tell the dragon of your adventures and express your intentions.\n");
        printf("The dragon is impressed and decides to let you keep a portion of the treasure!\n");
        printf("You emerge from the cave as a hero!\n");
        credits();
    } else {
        printf("Invalid choice! Please choose 'fight' or 'negotiate'.\n");
        dragon_encounter();
    }
}

void credits() {
    printf("==================================================\n");
    printf("                 Thanks for Playing!              \n");
    printf("                  The Forest Adventure              \n");
    printf("                       By You!                    \n");
    printf("==================================================\n");
    exit(0);
}