//MISTRAL-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 10

const char *fortunes[MAX_FORTUNES] = {
    "The future is bright and full of opportunity.",
    "Your hard work will pay off in the end.",
    "Beware of the unexpected.",
    "Good fortune is coming your way.",
    "Your courage will serve you well.",
    "Patience and perseverance will bring success.",
    "Trust your instincts and follow your heart.",
    "A new opportunity is on the horizon.",
    "Take calculated risks and reap the rewards.",
    "Your determination will overcome any obstacle."
};

void print_fortune(void) {
    int index;
    time_t t;

    time(&t);

    index = rand() % MAX_FORTUNES;

    printf("Fortune #%d: %s\n", index + 1, fortunes[index]);
}

int main(void) {
    srand(time(NULL));

    printf("Hello, traveler! Welcome to the Automated Fortune Teller.\n");
    printf("Let me tell you your fortune...\n");

    print_fortune();

    printf("Press enter to receive another fortune...\n");
    getchar();

    while (1) {
        print_fortune();
        printf("Press enter for another fortune or q to quit: ");
        if (getchar() == 'q') {
            break;
        }
        getchar();
    }

    printf("Farewell, traveler! May your future be filled with happiness and success!\n");

    return EXIT_SUCCESS;
}