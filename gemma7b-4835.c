//Gemma-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    time_t t;
    srand(time(NULL));

    // Crystal Ball Array
    char crystal_ball[4][4] = {
        { 'A', 'B', 'C', 'D' },
        { 'E', 'F', 'G', 'H' },
        { 'I', 'J', 'K', 'L' },
        { 'M', 'N', 'O', 'P' }
    };

    // Tarot Card Array
    char tarot_cards[5][5] = {
        { '1', '2', '3', '4', '5' },
        { '6', '7', '8', '9', '10' },
        { '11', '12', '13', '14', '15' },
        { '16', '17', '18', '19', '20' },
        { '21', '22', '23', '24', '25' }
    };

    // Oracle's Dice Roll
    int oracle_roll = rand() % 6 + 1;

    // Interpretation
    char interpretation[256];

    // Fortune Teller's Welcome
    printf("Welcome to the Crystal Oracle!\n");

    // Crystal Ball Reading
    printf("Your crystal ball reading is:\n");

    // Crystal Ball Number
    int crystal_ball_num = rand() % 4;

    // Crystal Ball Symbol
    printf("%c", crystal_ball[crystal_ball_num][rand() % 3]);

    // Tarot Card Reading
    printf("\nYour tarot card reading is:\n");

    // Tarot Card Number
    int tarot_card_num = rand() % 5;

    // Tarot Card Symbol
    printf("%c", tarot_cards[tarot_card_num][rand() % 4]);

    // Oracle's Prediction
    printf("\nThe Oracle's prediction is:\n");

    switch (oracle_roll)
    {
        case 1:
            strcpy(interpretation, "You will have a lucky day.");
            break;
        case 2:
            strcpy(interpretation, "You will face challenges.");
            break;
        case 3:
            strcpy(interpretation, "You will find love.");
            break;
        case 4:
            strcpy(interpretation, "You will have financial success.");
            break;
        case 5:
            strcpy(interpretation, "You will experience joy and happiness.");
            break;
    }

    // Oracle's Prediction Output
    printf("%s\n", interpretation);

    // Thank You
    printf("Thank you for visiting the Crystal Oracle!\n");

    return 0;
}