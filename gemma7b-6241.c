//Gemma-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: happy
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // Declare variables
    int num_cards;
    int card_values[5];
    char oracle_response[100];

    // Initialize variables
    num_cards = 0;
    card_values[0] = 0;
    card_values[1] = 0;
    card_values[2] = 0;
    card_values[3] = 0;
    card_values[4] = 0;
    oracle_response[0] = '\0';

    // Generate a random number of cards
    num_cards = rand() % 3 + 1;

    // Assign card values
    for(int i = 0; i < num_cards; i++)
    {
        card_values[i] = rand() % 5 + 1;
    }

    // Create an oracle response
    switch(num_cards)
    {
        case 1:
            sprintf(oracle_response, "One card reveals your hidden destiny. It is a %d.", card_values[0]);
            break;
        case 2:
            sprintf(oracle_response, "Two cards speak of your future. The first card is a %d, and the second card is a %d.", card_values[0], card_values[1]);
            break;
        case 3:
            sprintf(oracle_response, "Three cards illuminate your path. The first card is a %d, the second card is a %d, and the third card is a %d.", card_values[0], card_values[1], card_values[2]);
            break;
        case 4:
            sprintf(oracle_response, "Four cards guide you towards destiny. The first card is a %d, the second card is a %d, the third card is a %d, and the fourth card is a %d.", card_values[0], card_values[1], card_values[2], card_values[3]);
            break;
        case 5:
            sprintf(oracle_response, "Five cards whisper secrets of your fate. The first card is a %d, the second card is a %d, the third card is a %d, the fourth card is a %d, and the fifth card is a %d.", card_values[0], card_values[1], card_values[2], card_values[3], card_values[4]);
            break;
    }

    // Print the oracle response
    printf("%s", oracle_response);

    return 0;
}