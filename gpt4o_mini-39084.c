//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TIME_MACHINE_NAME "Chrono-Comedian 3000"
#define MAX_TIMES 10

typedef struct {
    int year;
    int month;
    int day;
    char joke[100];
} TimeTravelDestination;

void travelToTheFuture() {
    printf("Buckle up, we’re going to the FUTURE! \n");
    printf("Disclaimer: You might see robots everywhere wondering why humans are still buying toilet paper.\n");
}

void travelToThePast() {
    printf("Hold on tight, we’re going to the PAST! \n");
    printf("Disclaimer: Do not give your ancestors smartphones.\n");
}

void generateJoke(int year, char* joke) {
    sprintf(joke, "Why did the chicken cross the road in %d? To leave the current timeline!", year);
}

void displayTravelDestinations(TimeTravelDestination *destinations, int count) {
    printf("Here are some of the historic eras you can visit:\n");
    for (int i = 0; i < count; i++) {
        printf("Year: %d, Month: %d, Day: %d - Joke: %s\n",
               destinations[i].year, destinations[i].month,
               destinations[i].day, destinations[i].joke);
    }
}

int main() {
    srand(time(NULL));
    
    TimeTravelDestination destinations[MAX_TIMES];

    printf("Welcome to %s!\n", TIME_MACHINE_NAME);
    printf("Are you ready to visit the time continuum while laughing at silly jokes?!\n");
    
    // Generate random time travel destinations with jokes
    for (int i = 0; i < MAX_TIMES; i++) {
        destinations[i].year = rand() % 3000 + 1;  // Year between 1 and 3000
        destinations[i].month = rand() % 12 + 1;    // Month between 1 and 12
        destinations[i].day = rand() % 28 + 1;       // Day between 1 and 28
        generateJoke(destinations[i].year, destinations[i].joke);
    }

    char choice;
    do {
        printf("\nDo you want to travel to the (f)uture or the (p)ast? (q to quit): ");
        choice = getchar();
        getchar();  // Consume the newline character

        switch (choice) {
            case 'f':
                travelToTheFuture();
                break;
            case 'p':
                travelToThePast();
                break;
            case 'q':
                printf("Thanks for playing! Don't forget to leave a review in the timeline!\n");
                break;
            default:
                printf("I didn’t quite catch that... Are you from the past?\n");
                break;
        }

        if (choice == 'f' || choice == 'p') {
            printf("You can also choose a time to visit one of these funny destinations:\n");
            displayTravelDestinations(destinations, MAX_TIMES);
        }

        printf("Press Enter to continue...\n");
        while (getchar() != '\n');  // Wait for user to press Enter

    } while (choice != 'q');

    printf("Goodbye! Remember: Time flies, but jokes should never be stale!\n");
    
    return 0;
}