//MISTRAL-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Fortune Cookie Struct
typedef struct {
    char *fortune;
    int happy;
} fortune_cookie;

// Function to generate a random number between min and max (inclusive)
int random_number(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to generate a random fortune cookie
fortune_cookie generate_cookie() {
    fortune_cookie cookie;
    int mood = random_number(0, 2);

    switch (mood) {
        case 0:
            cookie.fortune = "May your day be filled with joy and laughter!";
            cookie.happy = 1;
            break;
        case 1:
            cookie.fortune = "Life is what happens when you're making other plans.";
            cookie.happy = 0;
            break;
        case 2:
            cookie.fortune = "Today is your lucky day!";
            cookie.happy = 1;
            break;
        default:
            cookie.fortune = "Error: Mood not recognized.";
            cookie.happy = -1;
    }

    return cookie;
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    printf("Welcome to the Automated Fortune Teller!\n");
    printf("Please turn over your cookie to reveal your fortune...\n\n");

    fortune_cookie cookie = generate_cookie();

    if (cookie.happy >= 0) {
        printf("%s\n", cookie.fortune);

        if (cookie.happy == 1) {
            printf("Yay! That's great news! :)\n");
        } else {
            printf("Well, that's not so great, but life goes on. :(\n");
        }
    } else {
        printf("Whoops! An error occurred. Please try again later.\n");
    }

    return 0;
}