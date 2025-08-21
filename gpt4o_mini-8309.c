//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void forestPath();
void meetFairy();
void findTreasure();
void playGame();

int main() {
    printf("Welcome to the Magical Forest Adventure!\n");
    printf("In this game, you'll explore a vibrant forest filled with cheerful creatures and delightful surprises.\n");
    printf("Are you ready to begin your journey? (yes/no): ");

    char choice[4];
    scanf("%3s", choice);
    
    if (strcmp(choice, "yes") == 0) {
        forestPath();
    } else {
        printf("No worries! Come back when you're ready for a joyful adventure!\n");
    }
    return 0;
}

void forestPath() {
    printf("\nYou step into the lush green forest. The sunlight filters through the trees,\n");
    printf("and you can hear the cheerful chirping of birds.\n");
    printf("As you walk deeper, you encounter a split in the path.\n");
    printf("Do you want to go left or right? (left/right): ");

    char choice[5];
    scanf("%4s", choice);

    if (strcmp(choice, "left") == 0) {
        meetFairy();
    } else if (strcmp(choice, "right") == 0) {
        findTreasure();
    } else {
        printf("Please choose a valid direction: left or right.\n");
        forestPath();
    }
}

void meetFairy() {
    printf("\nYou stroll down the left path and soon find a sparkling fairy!\n");
    printf("The fairy introduces herself as Twinkle! She offers you three magical options:\n");
    printf("1. Fly for a while\n");
    printf("2. Learn a magic trick\n");
    printf("3. Receive a wish\n");
    printf("What do you choose? (1/2/3): ");

    int option;
    scanf("%d", &option);
    
    switch (option) {
        case 1: 
            printf("You take flight with Twinkle, soaring above the trees and feeling the wind against your face! What a joyous experience!\n");
            break;
        case 2: 
            printf("The fairy teaches you a simple magic trick! You can now make small flowers bloom with just a wave of your hand!\n");
            break;
        case 3: 
            printf("Twinkle grants you a wish! You wish for happiness, and she sprinkles magic dust all around!\n");
            break;
        default:
            printf("That's not a valid option! Let's try again.\n");
            meetFairy();
            return;
    }
    printf("\nAfter a lovely time with Twinkle, you continue your adventure.\n");
    forestPath();
}

void findTreasure() {
    printf("\nYou walk down the right path and discover a treasure chest glittering in the dappled sunlight!\n");
    printf("You open the chest to find it filled with colorful candies and sparkling gems!\n");
    printf("What do you want to do next?\n");
    printf("1. Eat some candies\n");
    printf("2. Share with your new friends\n");
    printf("3. Take them home\n");
    printf("Choose wisely! (1/2/3): ");

    int option;
    scanf("%d", &option);
    
    switch (option) {
        case 1: 
            printf("You enjoy the delicious candies, and they fill your heart with joy!\n");
            break;
        case 2: 
            printf("You decide to share with the creatures of the forest. They all cheer and celebrate!\n");
            break;
        case 3: 
            printf("You take the colorful treasures home, ensuring happiness spreads wherever you go!\n");
            break;
        default:
            printf("That’s not a valid option! Let's try again.\n");
            findTreasure();
            return;
    }
    printf("\nWith a smile on your face, you resume your exploration of the magical forest!\n");
    forestPath();
}