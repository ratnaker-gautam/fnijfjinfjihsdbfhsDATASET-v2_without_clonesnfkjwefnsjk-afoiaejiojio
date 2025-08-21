//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MIN_YEAR 1900
#define MAX_YEAR 2100

int main(void) {
    srand(time(NULL));

    int birth_year = rand() % (MAX_YEAR - MIN_YEAR + 1) + MIN_YEAR;
    int age = MAX_YEAR - birth_year;
    int life_expectancy = 80;
    int years_left = life_expectancy - age;

    printf("You were born in %d.\n", birth_year);
    printf("You are %d years old.\n", age);
    printf("You have %d years left to live.\n", years_left);

    if (years_left > 40) {
        printf("You have a long life ahead of you.\n");
        switch(rand() % 4) {
        case 0: printf("You will have many great adventures.\n"); break;
        case 1: printf("You will find your true love.\n"); break;
        case 2: printf("You will make a lot of money.\n"); break;
        case 3: printf("You will become famous.\n"); break;
        }

    } else if (years_left > 20) {
        printf("You have a few decades left to enjoy.\n");
        switch(rand() % 4) {
        case 0: printf("You will travel to many different countries.\n"); break;
        case 1: printf("You will have a happy family life.\n"); break;
        case 2: printf("You will pursue your passions.\n"); break;
        case 3: printf("You will make a difference in the world.\n"); break;
        }

    } else {
        printf("You have a short life ahead of you.\n");
        switch(rand() % 4) {
        case 0: printf("You should live each day to the fullest.\n"); break;
        case 1: printf("You should spend time with loved ones.\n"); break;
        case 2: printf("You should pursue your dreams.\n"); break;
        case 3: printf("You should make amends with people you have wronged.\n"); break;
        }

    }

    return 0;
}