//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

void print_intro() {
    printf("Welcome to the Serene Forest Adventure!\n");
    printf("In this peaceful game, you will explore a lush forest.\n");
    printf("Choose wisely, and enjoy the beauty of nature.\n\n");
}

void explore_forest() {
    int choice;
    
    printf("You find yourself at the edge of a tranquil forest.\n");
    printf("1. Enter the forest\n");
    printf("2. Sit by the riverbank\n");
    printf("3. Return home\n");
    printf("Choose an action (1-3): ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            printf("You step into the forest, surrounded by tall trees and chirping birds.\n");
            printf("The air is fresh with the scent of pine. \n");
            explore_deeper();
            break;
        case 2:
            printf("You sit by the riverbank, listening to the soothing sound of flowing water.\n");
            rest();
            break;
        case 3:
            printf("You decide to return home.\n");
            printf("Thank you for visiting the Serene Forest. Goodbye!\n");
            exit(0);
        default:
            printf("Invalid choice! Try again.\n");
            explore_forest();
            break;
    }
}

void explore_deeper() {
    int choice;

    printf("\nAs you walk deeper into the forest, you encounter:\n");
    printf("1. A beautiful flower garden\n");
    printf("2. A wise old owl perched on a branch\n");
    printf("3. The path leading to a hidden waterfall\n");
    printf("Choose an action (1-3): ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            printf("You kneel down to admire the vibrant flowers.\n");
            printf("They emit a sweet fragrance, making you feel at peace.\n");
            explore_forest();
            break;
        case 2:
            printf("The wise old owl hoots softly and gives you a knowing look.\n");
            printf("You sense it has secrets of the forest to share.\n");
            listen_to_owl();
            break;
        case 3:
            printf("You follow the sound of rushing water to discover a hidden waterfall.\n");
            enjoy_waterfall();
            break;
        default:
            printf("Invalid choice! Try again.\n");
            explore_deeper();
            break;
    }
}

void listen_to_owl() {
    printf("\nThe owl speaks: 'The forest holds many wonders. Appreciate its beauty, and it will reward you.'\n");
    printf("You thank the owl and feel inspired.\n");
    explore_forest();
}

void enjoy_waterfall() {
    printf("\nYou stand before the magnificent waterfall, feeling the mist on your face.\n");
    printf("1. Take a moment to meditate\n");
    printf("2. Dip your feet in the cool water\n");
    printf("3. Return to the forest path\n");
    printf("Choose an action (1-3): ");
    
    int choice;
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            printf("You sit calmly and meditate, feeling a deep connection with nature.\n");
            printf("Refreshed, you return to explore more of the forest.\n");
            explore_forest();
            break;
        case 2:
            printf("You dip your feet into the cool water, enjoying the refreshing sensation.\n");
            printf("You feel rejuvenated and happy.\n");
            explore_forest();
            break;
        case 3:
            printf("You choose to return to the forest path, exploring the peaceful surroundings once more.\n");
            explore_forest();
            break;
        default:
            printf("Invalid choice! Try again.\n");
            enjoy_waterfall();
            break;
    }
}

void rest() {
    printf("\nAs you sit by the riverbank, time seems to stand still.\n");
    printf("You take a deep breath and appreciate the sound of nature.\n");
    printf("After a while, you feel contemplative and peaceful.\n");
    explore_forest();
}

int main() {
    print_intro();
    explore_forest();
    return 0;
}