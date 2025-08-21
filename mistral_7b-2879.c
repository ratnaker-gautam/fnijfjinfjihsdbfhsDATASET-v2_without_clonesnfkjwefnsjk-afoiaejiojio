//MISTRAL-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FORTUNES 10
#define FORTUNE_LENGTH 80

// Structure to store fortune data
typedef struct {
    char fortune[FORTUNE_LENGTH];
} Fortune;

Fortune fortunes[MAX_FORTUNES] = {
    {"Today is a day filled with opportunities. Embrace them with open arms!"},
    {"May your day be as sweet as honey and as bright as the sun!"},
    {"The stars are aligned in your favor today. Make the most of it!"},
    {"Good things come to those who wait. Be patient and stay positive!"},
    {"Your hard work and dedication will pay off soon. Hang in there!"},
    {"May your day be filled with love, laughter, and success!"},
    {"Today is a new beginning. Start fresh and make it a great one!"},
    {"The universe is conspiring in your favor today. Trust the process!"},
    {"May your day be filled with joy, peace, and harmony!"},
    {"You have the power to make your dreams a reality. Believe in yourself!"}
};

// Function to select a random fortune
int get_random_fortune(Fortune fortunes[], int size) {
    int random_index = rand() % size;
    return random_index;
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    int random_fortune_index = get_random_fortune(fortunes, MAX_FORTUNES);

    printf("-------------------------------------------\n");
    printf("|          Welcome to the Fortune Teller!   |\n");
    printf("|          Your fortune awaits...           |\n");
    printf("-------------------------------------------\n");

    printf("\n%s\n", fortunes[random_fortune_index].fortune);

    printf("\n-------------------------------------------\n");
    printf("|             Have a satisfied day!         |\n");
    printf("|                                          |\n");
    printf("|                                          |\n");
    printf("-------------------------------------------\n");

    return 0;
}