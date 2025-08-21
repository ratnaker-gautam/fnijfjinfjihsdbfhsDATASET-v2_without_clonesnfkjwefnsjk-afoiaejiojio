//MISTRAL-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FORTUNES 10

// Struct to store fortune data
typedef struct {
    char* message;
    int happiness;
} Fortune;

// Initialize fortune array with some peaceful fortunes
Fortune fortunes[MAX_FORTUNES] = {
    {"May the wind carry your worries away and the sun light your path.", 10},
    {"Your journey may be long, but the scenery is beautiful.", 9},
    {"A gentle breeze whispers a solution to your problem.", 8},
    {"The universe is conspiring to bring you joy and peace.", 7},
    {"Patience and perseverance will lead you to your goal.", 6},
    {"A kind word or deed can bring great happiness to someone else.", 5},
    {"Your heart is a garden, and love is the rain that makes it grow.", 4},
    {"Even the smallest act of kindness can have a ripple effect.", 3},
    {"The stars are aligned in your favor today.", 2},
    {"Take a deep breath and let the beauty of the world surround you.", 1}
};

// Function to print a random fortune
void print_fortune(void) {
    srand(time(NULL));
    int index = rand() % MAX_FORTUNES;
    printf("\n%s\n", fortunes[index].message);
    printf("Your happiness level for today is: %d.\n", fortunes[index].happiness);
}

int main(void) {
    // Initialize RNG
    srand(time(NULL));

    // Print introduction message
    printf("Welcome to the Peaceful Fortune Teller!\n");
    printf("May this program bring you some peace and joy in your day.\n\n");

    // Call fortune function multiple times
    for (int i = 0; i < 3; i++) {
        print_fortune();
    }

    return 0;
}