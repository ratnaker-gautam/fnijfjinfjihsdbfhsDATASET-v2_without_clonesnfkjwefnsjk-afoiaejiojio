//GEMINI-pro DATASET v1.0 Category: Dice Roller ; Style: ephemeral
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

int main(void) {
    srand(time(NULL));
    int dice1, dice2, sum;
    dice1 = rand() % 6 + 1;
    dice2 = rand() % 6 + 1;
    sum = dice1 + dice2;
    printf("The sum is %d\n", sum);
    
    switch (sum) {
        case 2:
            printf("Snake eyes!\n");
            break;
        case 3:
            printf("Ace deuce!\n");
            break;
        case 4:
            printf("Easy four!\n");
            break;
        case 5:
            printf("Fever five!\n");
            break;
        case 6:
            printf("Sixes!\n");
            break;
        case 7:
            printf("Lucky seven!\n");
            break;
        case 8:
            printf("Eight is great!\n");
            break;
        case 9:
            printf("Nine!\n");
            break;
        case 10:
            printf("Ten again!\n");
            break;
        case 11:
            printf("Yo!\n");
            break;
        case 12:
            printf("Boxcars!\n");
            break;
        default:
            printf("Something went wrong!\n");
            break;
    }
    
    return 0;
}