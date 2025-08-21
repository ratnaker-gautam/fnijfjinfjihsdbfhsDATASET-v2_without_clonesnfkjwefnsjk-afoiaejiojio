//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

void introduction() {
    printf("Welcome to the Enchanted Forest Adventure!\n");
    printf("You find yourself standing at the edge of a mystical forest.\n");
    printf("Your goal is to explore the forest and find the hidden treasure.\n");
    printf("Be mindful of the choices you make, as they will impact your journey!\n");
}

void choose_path() {
    int choice;
    printf("You can go:\n");
    printf("1. Left towards the dark thicket\n");
    printf("2. Right towards the glowing path\n");
    printf("Choose a path (1 or 2): ");
    scanf("%d", &choice);

    if (choice == 1) {
        printf("You venture into the dark thicket...\n");
        printf("It's eerily quiet, and the trees seem to close in on you.\n");
        int encounter = rand() % 2;
        if (encounter == 0) {
            printf("Suddenly, a wild beast appears! You must fight!\n");
            printf("You bravely face the beast!\n");
            if (rand() % 2) {
                printf("You defeated the beast! You can continue your adventure.\n");
                choose_next_move();
            } else {
                printf("The beast overpowers you. You have lost your life.\n");
                exit(0);
            }
        } else {
            printf("You find a hidden stash of gems! You gain valuable treasure!\n");
            choose_next_move();
        }
    } else if (choice == 2) {
        printf("You walk along the glowing path...\n");
        printf("You come across a wise old wizard.\n");
        printf("He offers you a choice:\n");
        printf("1. Ask for wisdom\n");
        printf("2. Ask for riches\n");
        printf("Choose wisely (1 or 2): ");
        scanf("%d", &choice);
        if (choice == 1) {
            printf("The wizard shares his wisdom!\n");
            printf("You learn secrets of the forest that will aid you.\n");
            choose_next_move();
        } else {
            printf("The wizard grants you a bag of gold!\n");
            choose_next_move();
        }
    } else {
        printf("Invalid choice! You stand still and the forest consumes you.\n");
        exit(0);
    }
}

void choose_next_move() {
    int choice;
    printf("What do you want to do next?\n");
    printf("1. Continue deeper into the forest\n");
    printf("2. Head back to safety\n");
    printf("Choose an option (1 or 2): ");
    scanf("%d", &choice);

    if (choice == 1) {
        choose_final_challenge();
    } else {
        printf("You safely return home, but the treasure remains hidden.\n");
        exit(0);
    }
}

void choose_final_challenge() {
    printf("You delve deeper into the forest...\n");
    printf("After a while, you arrive at a massive ancient tree.\n");
    printf("A riddle is inscribed on its trunk:\n");
    printf("\"I speak without a mouth and hear without ears. I have no body, but I come alive with the wind. What am I?\"\n");
    
    char answer[100];
    printf("Type your answer: ");
    scanf(" %[^\n]", answer);

    if (strcmp(answer, "echo") == 0) {
        printf("Correct! The tree opens a secret passage.\n");
        printf("You find the hidden treasure!\n");
        printf("Congratulations, adventurer! You have won the game!\n");
    } else {
        printf("Incorrect! The ground shakes and you fall into a pit.\n");
        printf("Game Over.\n");
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    introduction();
    choose_path();
    return 0;
}