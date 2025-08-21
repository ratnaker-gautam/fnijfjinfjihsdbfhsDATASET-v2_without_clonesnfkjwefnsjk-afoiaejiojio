//MISTRAL-7B DATASET v1.0 Category: Math exercise ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HAT_COLOR_RED 1
#define HAT_COLOR_BLUE 2
#define HAT_COLOR_GREEN 3
#define HAT_COLOR_YELLOW 4

typedef struct {
    int color;
    int number;
} HatMagic;

void hat_magic(HatMagic* hat) {
    hat->color = rand() % 5;
    hat->number = rand() % 10 + 1;
}

int main() {
    srand(time(NULL));
    HatMagic my_hat;

    printf("Welcome, adventurer! I have a magical hat that can generate random numbers. Prepare yourself!\n");
    printf("Turning the hat...\n");
    hat_magic(&my_hat);
    printf("The hat is now magically filled with color %d and number %d.\n", my_hat.color, my_hat.number);

    switch(my_hat.color) {
        case HAT_COLOR_RED:
            printf("Congratulations, you have drawn the Red card! You will receive a double number.\n");
            my_hat.number *= 2;
            break;
        case HAT_COLOR_BLUE:
            printf("You have drawn the Blue card! You will receive a negative number.\n");
            my_hat.number *= -1;
            break;
        case HAT_COLOR_GREEN:
            printf("You have drawn the Green card! You will receive a random even number.\n");
            do {
                my_hat.number = rand() % 10 + 1;
            } while(my_hat.number % 2 != 0);
            break;
        case HAT_COLOR_YELLOW:
            printf("You have drawn the Yellow card! You will receive a random prime number.\n");
            do {
                my_hat.number = rand() % 50 + 2;
            } while(!isprime(my_hat.number));
            break;
    }

    printf("Your random number is: %d\n", my_hat.number);

    return 0;
}

int isprime(int number) {
    if (number <= 1) {
        return 0;
    }
    for (int i = 2; i <= number/2; i++) {
        if (number % i == 0) {
            return 0;
        }
    }
    return 1;
}