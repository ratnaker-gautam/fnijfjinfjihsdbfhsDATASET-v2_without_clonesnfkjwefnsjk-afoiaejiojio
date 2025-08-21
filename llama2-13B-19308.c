//LLAMA2-13B DATASET v1.0 Category: Syntax parsing ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>

#define LOVE 10
#define HUG 20
#define KISS 30

const char* romantic_messages[] = {
    "You are the sunshine to my sky.",
    "You are the stars that light my way.",
    "You are the reason I smile every day.",
    "You are the beat of my heart.",
    "You are the melody that fills my soul.",
};

int main() {
    int love = 0;
    char name[50];

    printf("What is your name, my love? ");
    fgets(name, 50, stdin);

    while (1) {
        printf("You have captured my heart with your beauty and grace. "
               "I love you %d, my %s.",
               love, name);

        switch (getchar()) {
            case 'H':
                love += HUG;
                break;
            case 'K':
                love += KISS;
                break;
            case 'L':
                love += LOVE;
                break;
            default:
                printf("I don't understand. Please enter a valid "
                       "response.\n");
                break;
        }

        if (love > 100) {
            break;
        }
    }

    printf("Forever and always, my %s.", name);

    return 0;
}