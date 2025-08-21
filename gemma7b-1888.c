//Gemma-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void shuffle(int *arr, int n)
{
    srand(time(NULL));
    for (int i = 0; i < n; i++)
    {
        int r = rand() % n;
        int temp = arr[i];
        arr[i] = arr[r];
        arr[r] = temp;
    }
}

int main()
{
    int cards[] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};
    shuffle(cards, 11);
    int card = cards[0];
    switch (card)
    {
        case 2:
            printf("Your destiny is shrouded in mystery, my dear Watson.\n");
            break;
        case 3:
            printf("Beware of the devil's pawn, it will bring you misfortune.\n");
            break;
        case 4:
            printf("A journey awaits you, prepare for a thrilling adventure.\n");
            break;
        case 5:
            printf("Love and prosperity are yours, but be mindful of the fleeting nature of all things.\n");
            break;
        case 6:
            printf("You will triumph over adversity, but remember, fortune favors the bold.\n");
            break;
        case 7:
            printf("A hidden treasure is yours, seek it and you will find greatness.\n");
            break;
        case 8:
            printf("Beware of false promises, they will lead you astray.\n");
            break;
        case 9:
            printf("You will face challenges, but with strength and determination, you will overcome.\n");
            break;
        case 10:
            printf("A new beginning is yours, full of possibilities.\n");
            break;
        case 11:
            printf("The stars align in your favor, prepare for a lucky day.\n");
            break;
        case 12:
            printf("You are destined for greatness, my dear Watson, but remember, greatness comes with responsibility.\n");
            break;
    }
    return 0;
}