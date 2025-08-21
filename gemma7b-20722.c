//Gemma-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    time_t t;
    srand(time(&t));

    int num_cards = rand() % 5 + 1;
    int card_choices[num_cards];

    for (int i = 0; i < num_cards; i++)
    {
        card_choices[i] = rand() % 5 + 1;
    }

    fortune_teller(card_choices, num_cards);

    return 0;
}

void fortune_teller(int *cards, int num_cards)
{
    if (num_cards == 0)
    {
        return;
    }

    int card_number = cards[0];

    switch (card_number)
    {
        case 1:
            printf("You have drawn a card of destiny.\n");
            break;
        case 2:
            printf("You have drawn a card of love.\n");
            break;
        case 3:
            printf("You have drawn a card of wealth.\n");
            break;
        case 4:
            printf("You have drawn a card of health.\n");
            break;
        case 5:
            printf("You have drawn a card of luck.\n");
            break;
    }

    fortune_teller(cards + 1, num_cards - 1);
}