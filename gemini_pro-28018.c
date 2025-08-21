//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

void pauseForEffect(int min, int max) {
    float seconds = min + rand() % ((max + 1) - min);
    sleep(seconds);
}

void displayIntro() {
    printf("Welcome to the Cosmic Crystal Ball!\n");
    printf("Come, my curious seeker, let me unravel the tapestry of your future.\n");
    printf("Concentrate on your deepest desires and ask your question.\n");
    printf("Then, gaze into the crystal and await your destiny...\n");
    pauseForEffect(3, 5);
}

void displayFortune(int fortuneNum) {
    switch (fortuneNum) {
        case 1:
            printf("The stars align in your favor. Your path will be illuminated.\n");
            printf("Embrace the opportunities that come your way and you shall prosper.\n");
            break;
        case 2:
            printf("A storm is brewing, but fear not. Your spirit will guide you through.\n");
            printf("Stay grounded and seek solace in your inner strength.\n");
            break;
        case 3:
            printf("A journey awaits, filled with adventure and discovery.\n");
            printf("Prepare your heart for the wonders that lie ahead.\n");
            break;
        case 4:
            printf("A new chapter begins. Embrace the unknown with courage and grace.\n");
            printf("Let go of the past and pave the way for a future filled with promise.\n");
            break;
        case 5:
            printf("Love's embrace awaits you. Open your heart and let it fill you with bliss.\n");
            printf("Remember, true love transcends all boundaries.\n");
            break;
        case 6:
            printf("Wealth and prosperity are on the horizon. Your hard work will be rewarded.\n");
            printf("Invest wisely and share your abundance with those in need.\n");
            break;
        case 7:
            printf("A time of rest and rejuvenation is upon you. Nurture your body and soul.\n");
            printf("Seek solace in nature and embrace the simple pleasures of life.\n");
            break;
        case 8:
            printf("A challenge lies ahead, but it is an opportunity for growth and transformation.\n");
            printf("Face it with determination and you will emerge stronger than ever.\n");
            break;
        case 9:
            printf("Listen to your intuition. Your inner wisdom will guide you towards your destiny.\n");
            printf("Trust your gut feeling and let it lead you to your highest path.\n");
            break;
        case 10:
            printf("Remember, your future is not set in stone. You have the power to shape it.\n");
            printf(" Embrace the present moment and manifest your dreams through your actions.\n");
            break;
    }
}

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Display intro
    displayIntro();

    // Pause for user input
    pauseForEffect(5, 10);

    // Generate a random fortune number
    int fortuneNum = rand() % 10 + 1;

    // Display fortune
    displayFortune(fortuneNum);

    return 0;
}