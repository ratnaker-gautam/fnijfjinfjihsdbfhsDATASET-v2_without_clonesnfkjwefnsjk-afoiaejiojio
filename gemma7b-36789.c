//Gemma-7B DATASET v1.0 Category: Benchmarking ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void eat_me_a_banana(int bananas_left)
{
    switch (bananas_left)
    {
        case 0:
            printf("No bananas left! Please try again.\n");
            break;
        case 1:
            printf("You have one banana left. Enjoy!\n");
            break;
        case 2:
            printf("You have two bananas left. Eat two and come back for more!\n");
            break;
        default:
            printf("You have more than two bananas. Eat two and come back for more.\n");
            break;
    }
    exit(0);
}

int main()
{
    int bananas_left = 5;
    time_t t = time(NULL);
    srand(t);
    int random_num = rand() % 10;

    switch (random_num)
    {
        case 0:
            bananas_left = 0;
            eat_me_a_banana(bananas_left);
            break;
        case 1:
            bananas_left = 1;
            eat_me_a_banana(bananas_left);
            break;
        case 2:
            bananas_left = 2;
            eat_me_a_banana(bananas_left);
            break;
        default:
            bananas_left = 3;
            eat_me_a_banana(bananas_left);
            break;
    }

    return 0;
}