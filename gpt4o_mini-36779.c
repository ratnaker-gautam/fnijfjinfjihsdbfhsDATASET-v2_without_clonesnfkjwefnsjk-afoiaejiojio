//GPT-4o-mini DATASET v1.0 Category: Game ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

void display_intro() {
    printf("***********************************************************\n");
    printf("       Welcome to the Enchanted Love Story Adventure!      \n");
    printf("***********************************************************\n");
    printf("In a world filled with magic and wonder, your heart is drawn to a beautiful soul.\n");
    printf("Will you find true love, or will you face heartbreak? The choice is yours!\n");
    printf("***********************************************************\n\n");
}

void first_choice() {
    int choice;
    printf("You encounter a mysterious figure in the forest, cloaked in shimmering light.\n");
    printf("Do you:\n");
    printf("1. Approach the figure with curiosity.\n");
    printf("2. Walk away, fearing the unknown.\n");
    printf("Enter your choice (1 or 2): ");
    scanf("%d", &choice);
    
    if (choice == 1) {
        printf("\nYou bravely step forward, and the figure reveals herself as the love of your life, Elara.\n");
        second_choice();
    } else {
        printf("\nYou walk away, but a sense of regret tingles in your heart. You lost your chance with Elara...\n");
        ending("heartbreak");
    }
}

void second_choice() {
    int choice;
    printf("\nElara smiles warmly and asks if you want to visit a magical waterfall.\n");
    printf("Do you:\n");
    printf("1. Accept her invitation and take her hand.\n");
    printf("2. Hesitate and ask more about the waterfall.\n");
    printf("Enter your choice (1 or 2): ");
    scanf("%d", &choice);
    
    if (choice == 1) {
        printf("\nYou hold her hand and together you wander to the waterfall, where love blossoms.\n");
        ending("true_love");
    } else {
        printf("\nElara patiently explains the wonder of the waterfall, but she seems disappointed by your hesitation.\n");
        ending("lost_opportunity");
    }
}

void ending(char *outcome) {
    if (strcmp(outcome, "true_love") == 0) {
        printf("\nThe waterfall sparkles in the moonlight as you share a passionate kiss, knowing you found true love.\n");
        printf("Together, you make promises to cherish each other forever.\n");
    } else if (strcmp(outcome, "heartbreak") == 0) {
        printf("\nAs you walk away, you can't help but feel the warmth of what could have been.\n");
        printf("Your heart aches, knowing Elara was your missed destiny.\n");
    } else if (strcmp(outcome, "lost_opportunity") == 0) {
        printf("\nThough Elara explains the beauty of the waterfall, you see her heart drift away.\n");
        printf("Regret swirls within you as she fades into the magic of the night.\n");
    }
    
    printf("***********************************************************\n");
    printf("Thank you for playing the Enchanted Love Story Adventure!\n");
    printf("***********************************************************\n");
}

int main() {
    display_intro();
    first_choice();
    return 0;
}