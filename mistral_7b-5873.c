//MISTRAL-7B DATASET v1.0 Category: Terminal Based Game ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MIN_NUM 1
#define MAX_NUM 10

int main() {
    int mystery_num, user_num, guess_count = 0;
    char mystery_char;

    srand(time(NULL));

    printf("\n*********************************\n");
    printf("* Welcome to Mystery Box Game! *\n");
    printf("* Guess what number or char is *\n");
    printf("* inside the box?!            *\n");
    printf("*********************************\n\n");

    if (rand() % 2) {
        mystery_num = rand() % (MAX_NUM + 1);
        printf("Your mystery number is: %d\n", mystery_num);
    } else {
        mystery_char = rand() % 26 + 'A';
        printf("Your mystery char is: %c\n", mystery_char);
    }

    do {
        printf("\nEnter your guess: ");
        scanf("%d%*c", &user_num);

        if (rand() % 2) {
            if (user_num > mystery_num) {
                printf("Too high! Try again.\n");
            } else if (user_num < mystery_num) {
                printf("Too low! Try again.\n");
            } else {
                printf("Congratulations! You guessed it right.\n");
                printf("You took %d tries.\n", guess_count);
                break;
            }
        } else {
            if (user_num == mystery_char) {
                printf("Congratulations! You guessed it right.\n");
                printf("You took %d tries.\n", guess_count);
                break;
            } else {
                printf("Incorrect char! Try again.\n");
            }
        }

        guess_count++;

    } while (1);

    return 0;
}