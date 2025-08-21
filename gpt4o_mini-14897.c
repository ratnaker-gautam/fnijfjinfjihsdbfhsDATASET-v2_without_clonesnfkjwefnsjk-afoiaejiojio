//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOVE_LETTERS 5
#define MAX_CHOICE 3

typedef struct {
    char letter[100];
} LoveLetter;

typedef struct {
    char name[50];
    int lovePoints;
    LoveLetter letters[MAX_LOVE_LETTERS];
} Character;

void displayIntro(Character *romeo, Character *juliet);
void displayChoices();
void receiveLoveLetter(Character *sender, Character *receiver);
void readLoveLetters(Character *character);
void settleConflict(Character *romeo, Character *juliet);
void interact(Character *romeo, Character *juliet);
void endGame(Character *romeo, Character *juliet);

int main() {
    srand(time(0));

    Character romeo, juliet;
    strcpy(romeo.name, "Romeo");
    romeo.lovePoints = 0;

    strcpy(juliet.name, "Juliet");
    juliet.lovePoints = 0;

    displayIntro(&romeo, &juliet);
    
    while (romeo.lovePoints < 10 && juliet.lovePoints < 10) {
        interact(&romeo, &juliet);
    }

    endGame(&romeo, &juliet);
    return 0;
}

void displayIntro(Character *romeo, Character *juliet) {
    printf("In the fair city of Verona, love blooms between two star-crossed lovers,\n");
    printf("It is the tale of %s and %s...\n", romeo->name, juliet->name);
}

void displayChoices() {
    printf("\nChoose an action:\n");
    printf("1. Send a Love Letter\n");
    printf("2. Read Love Letters\n");
    printf("3. Settle a Conflict\n");
    printf("Enter your choice (1-3): ");
}

void receiveLoveLetter(Character *sender, Character *receiver) {
    if (sender->lovePoints >= MAX_LOVE_LETTERS) {
        printf("\n%s cannot send any more letters.\n", sender->name);
        return;
    }

    printf("Enter your love letter for %s: ", receiver->name);
    getchar(); // Consume newline from previous input
    fgets(sender->letters[sender->lovePoints].letter, 100, stdin);
    sender->letters[sender->lovePoints].letter[strcspn(sender->letters[sender->lovePoints].letter, "\n")] = 0;
    sender->lovePoints++;

    printf("%s has sent a letter to %s!\n", sender->name, receiver->name);
}

void readLoveLetters(Character *character) {
    printf("\n%s's Love Letters:\n", character->name);
    for (int i = 0; i < character->lovePoints; i++) {
        printf("Letter %d: %s\n", i + 1, character->letters[i].letter);
    }
}

void settleConflict(Character *romeo, Character *juliet) {
    printf("A conflict arises between %s and %s...\n", romeo->name, juliet->name);
    
    printf("Choose a resolution method:\n");
    printf("1. Apologize\n");
    printf("2. Make a Compromise\n");
    printf("3. Walk Away\n");
    printf("Enter your choice (1-3): ");

    int choice;
    scanf("%d", &choice);
    switch(choice) {
        case 1:
            printf("%s apologizes to %s, mending their relationship.\n", romeo->name, juliet->name);
            romeo->lovePoints += 2;
            juliet->lovePoints += 2;
            break;
        case 2:
            printf("%s and %s agree to meet halfway.\n", romeo->name, juliet->name);
            romeo->lovePoints += 3;
            juliet->lovePoints += 3;
            break;
        case 3:
            printf("%s chooses to walk away, leaving the conflict unresolved.\n", romeo->name);
            break;
        default:
            printf("Invalid choice!\n");
    }
}

void interact(Character *romeo, Character *juliet) {
    displayChoices();
    
    int choice;
    scanf("%d", &choice);
    switch(choice) {
        case 1:
            receiveLoveLetter(romeo, juliet);
            break;
        case 2:
            readLoveLetters(romeo);
            readLoveLetters(juliet);
            break;
        case 3:
            settleConflict(romeo, juliet);
            break;
        default:
            printf("Invalid choice! Choose again.\n");
    }
}

void endGame(Character *romeo, Character *juliet) {
    printf("\nThe tale comes to an end...\n");
    if (romeo->lovePoints >= 10) {
        printf("%s has won the love of %s!\n", romeo->name, juliet->name);
    } else if (juliet->lovePoints >= 10) {
        printf("%s has captured the heart of %s!\n", juliet->name, romeo->name);
    } else {
        printf("Their love was never meant to be...\n");
    }
}