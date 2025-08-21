//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define THRESHOLD 25  // The ideal temperature in degrees Celsius
#define HIGH_ALERT 30 // High temperature alert
#define LOW_ALERT 15  // Low temperature alert

void nobleGreeting() {
    printf("Hark! Gather 'round, fair knights and lords,\n");
    printf("Forsooth, we embark upon a quest to maintain\n");
    printf("The temperature of this noble keep!\n\n");
}

void displayTemperature(int temperature) {
    printf("The air doth feel a temperature of %d degrees Celsius.\n", temperature);
}

void checkTemperature(int temperature) {
    if (temperature > HIGH_ALERT) {
        printf("Alas! The temperature hath risen beyond the threshold of comfort!\n");
        printf("Sound the alarm! Summon the squires to quell the fiery furnace!\n");
    } else if (temperature < LOW_ALERT) {
        printf("Ye heavens! The temperature doth fall below the threshold of warmth!\n");
        printf("Rally the wizards to conjure warmth anew!\n");
    } else {
        printf("All is well within the keep! The temperature is at a noble %d degrees Celsius.\n", temperature);
    }
}

int fetchCurrentTemperature() {
    return rand() % 41; // Random temperature between 0 to 40 degrees Celsius
}

void nightlyWatch() {
    printf("As the watchful knights take their places,\n");
    printf("We shall begin our nightly vigil over the temperature!\n\n");
}

void farewellMessage() {
    printf("Thus ends our humble venture for today.\n");
    printf("May the fates keep our keep warm and temperate!\n");
}

int main() {
    srand(time(0)); // Seed the random number generator

    nobleGreeting();
    
    nightlyWatch();

    for (int i = 0; i < 5; i++) { // Check temperature 5 times
        int temperature = fetchCurrentTemperature();
        displayTemperature(temperature);
        checkTemperature(temperature);
        printf("-------------------------------------------------------------------\n");
        sleep(1); // Delay for a brief moment to mimic time passing (1 second)
    }

    farewellMessage(); 
    
    return 0;
}