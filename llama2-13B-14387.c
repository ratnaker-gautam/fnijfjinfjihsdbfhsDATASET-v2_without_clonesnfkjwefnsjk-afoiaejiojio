//LLAMA2-13B DATASET v1.0 Category: Game ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SURPRISED 1

int main() {
    int i, j, k, l;
    char str[100];

    // Generate a random number between 1 and 10
    srand(time(NULL));
    int num = rand() % 10 + 1;

    // Print a message based on the number generated
    switch (num) {
        case 1:
            printf("Oh my gosh, I just won the lottery! 💰🎉\n");
            break;
        case 2:
            printf("What just happened? Did I really just see a UFO? 🛸👽\n");
            break;
        case 3:
            printf("I just found a million dollars in my backyard! 💰🌳\n");
            break;
        case 4:
            printf("I just got invited to a secret party with my favorite celebrity! 🎉👯\n");
            break;
        case 5:
            printf("I just discovered a new planet with alien life! 🚀👽\n");
            break;
        case 6:
            printf("I just got a new pet dragon! 🐉🐉\n");
            break;
        case 7:
            printf("I just won a trip to outer space! 🛸👽\n");
            break;
        case 8:
            printf("I just became a superhero! 🦸‍♂️💪\n");
            break;
        case 9:
            printf("I just found a magical lamp with a genie inside! 🐰🔥\n");
            break;
        case 10:
            printf("I just discovered a time machine! 🕰️🔮\n");
            break;
        default:
            printf("Wow, that's strange... I think I just saw a unicorn! 🦄😳\n");
            break;
    }

    // Ask the user for their name and print a surprised message based on their input
    printf("What's your name? ");
    fgets(str, 100, stdin);
    printf("Wow, you're named %s? That's so... surprising! 😱👀\n", str);

    return 0;
}