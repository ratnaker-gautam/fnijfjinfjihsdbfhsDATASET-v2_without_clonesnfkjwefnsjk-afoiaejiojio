//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100

void showInstructions();
void startGame();
void choosePath();
void fightMonster();
void findTreasure();
void encounterOldMan();

int main() {
    showInstructions();
    startGame();
    return 0;
}

void showInstructions() {
    printf("Welcome to the Text-Based Adventure Game!\n");
    printf("You will embark on a thrilling journey filled with mysteries and challenges.\n");
    printf("Make choices that will lead you to victory or doom.\n");
    printf("Type your choices clearly when prompted. Good luck!\n\n");
}

void startGame() {
    char input[MAX_INPUT];
    
    printf("You wake up in a mysterious forest. Do you want to explore? (yes/no)\n");
    fgets(input, MAX_INPUT, stdin);
    
    if (strncmp(input, "yes", 3) == 0) {
        choosePath();
    } else {
        printf("You decided to stay put. The adventure ends here.\n");
    }
}

void choosePath() {
    char input[MAX_INPUT];
    printf("You see two paths ahead: one leading to a dark cave and the other to a shimmering river.\n");
    printf("Which path will you take? (cave/river)\n");
    fgets(input, MAX_INPUT, stdin);
    
    if (strncmp(input, "cave", 4) == 0) {
        fightMonster();
    } else if (strncmp(input, "river", 5) == 0) {
        findTreasure();
    } else {
        printf("Invalid choice. Please try again.\n");
        choosePath();
    }
}

void fightMonster() {
    printf("You enter the dark cave and suddenly a fierce monster appears!\n");
    printf("Do you want to fight or flee? (fight/flee)\n");
    
    char input[MAX_INPUT];
    fgets(input, MAX_INPUT, stdin);
    
    if (strncmp(input, "fight", 5) == 0) {
        printf("You bravely fight the monster and defeat it!\n");
        encounterOldMan();
    } else {
        printf("You fled the cave safely but missed a chance for glory. The adventure ends here.\n");
    }
}

void findTreasure() {
    printf("You walk to the river and discover a hidden treasure chest!\n");
    printf("Do you want to open it? (yes/no)\n");
    
    char input[MAX_INPUT];
    fgets(input, MAX_INPUT, stdin);
    
    if (strncmp(input, "yes", 3) == 0) {
        printf("You opened the chest and found gold and jewels! You are rich!\n");
        printf("Congratulations, you have completed your adventure successfully!\n");
    } else {
        printf("You decided to leave the treasure untouched. The adventure ends here.\n");
    }
}

void encounterOldMan() {
    printf("After defeating the monster, you find a wise old man who offers you a magical artifact.\n");
    printf("Do you accept the gift? (yes/no)\n");
    
    char input[MAX_INPUT];
    fgets(input, MAX_INPUT, stdin);
    
    if (strncmp(input, "yes", 3) == 0) {
        printf("You accepted the artifact! With it, you become a legendary hero!\n");
        printf("Thank you for playing the Text-Based Adventure Game!\n");
    } else {
        printf("You politely decline the gift and walk away. The adventure ends here.\n");
    }
}