//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void welcomeMessage() {
    printf("Welcome to 'Whispers of the Heart'\n");
    printf("In this journey, you will navigate through a romantic tale.\n");
    printf("Make choices and see how your story unfolds.\n\n");
}

void choiceOne() {
    printf("You find yourself in a beautiful park filled with blooming flowers.\n");
    printf("You see two paths ahead: one leads to a serene lake and the other to a vibrant music festival.\n");
    printf("1. Take the path to the lake.\n");
    printf("2. Head to the music festival.\n");

    int choice;
    scanf("%d", &choice);

    if (choice == 1) {
        printf("You sit by the lake, mesmerized by the gentle ripples of water.\n");
        printf("As you lose yourself in thought, you see a figure approaching...\n");
        choiceLake();
    } else if (choice == 2) {
        printf("You are engulfed by lively music and laughter.\n");
        printf("The atmosphere is filled with joy and excitement.\n");
        choiceFestival();
    } else {
        printf("Invalid choice. Please choose again.\n");
        choiceOne();
    }
}

void choiceLake() {
    printf("It's a charming stranger with a warm smile.\n");
    printf("They introduce themselves as Alex.\n");
    printf("1. Start a conversation with Alex.\n");
    printf("2. Smile and continue to enjoy the view.\n");

    int choice;
    scanf("%d", &choice);

    if (choice == 1) {
        printf("You engage in a delightful conversation about dreams and aspirations.\n");
        printf("The chemistry is undeniable, and the moment feels magical.\n");
        printf("1. Ask Alex out for coffee.\n");
        printf("2. Exchange numbers to stay in touch.\n");

        scanf("%d", &choice);
        if (choice == 1) {
            printf("You both stroll to a nearby café, the air filled with anticipation...\n");
            // Further story development can be added here
        } else if (choice == 2) {
            printf("You exchange numbers, your heart fluttering at the thought of seeing them again.\n");
            // Further story development can be added here
        } else {
            printf("Invalid choice. Let's go back to the conversation.\n");
            choiceLake();
        }
    } else if (choice == 2) {
        printf("You enjoy the peacefulness of the lake, feeling at one with nature.\n");
        // Further narrative development can be added here
    } else {
        printf("Invalid choice. Please choose again.\n");
        choiceLake();
    }
}

void choiceFestival() {
    printf("Among the crowd, a thrilling dance performance captures your attention.\n");
    printf("A dancer catches your eye, and your heart races.\n");
    printf("1. Join the dance circle.\n");
    printf("2. Watch from the sidelines.\n");

    int choice;
    scanf("%d", &choice);

    if (choice == 1) {
        printf("You join the dancers, feeling alive and free.\n");
        printf("As you dance, you lock eyes with the dancer, whose name is Jamie.\n");
        printf("1. Invite Jamie to dance with you.\n");
        printf("2. Compliment Jamie on their performance.\n");

        scanf("%d", &choice);
        if (choice == 1) {
            printf("You dance together, twirling and laughing, creating a connection that feels timeless.\n");
            // Further story development can be added here
        } else if (choice == 2) {
            printf("Jamie smiles, clearly flattered, the sparks of romance begin to fly.\n");
            // Further story development can be added here
        } else {
            printf("Invalid choice. Let's go back.\n");
            choiceFestival();
        }
    } else if (choice == 2) {
        printf("You enjoy the performance, enchanted, but feeling a little shy.\n");
        // Further narrative development can be added here
    } else {
        printf("Invalid choice. Please choose again.\n");
        choiceFestival();
    }
}

int main() {
    welcomeMessage();
    choiceOne();
    printf("Thank you for playing 'Whispers of the Heart'.\n");
    return 0;
}