//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define SUN "☀️"
#define MERCURY "🌑"
#define VENUS "🌍"
#define EARTH "🌎"
#define MARS "🔴"
#define JUPITER "🪐"
#define SATURN "💍"
#define URANUS "🔵"
#define NEPTUNE "🌊"

void printSolarSystem(int day) {
    printf("\nDay %d in the Galaxy of Hilarity!\n", day);
    printf("Observing the Solar System Boss:\n");
    printf("        %s\n", SUN);
    printf("            |  \n");
    printf("    %s ~~~ ~ ~ ~ %s\n", MERCURY, VENUS);
    printf("           |        |\n");
    printf("%s _____ ~  %s ~  ~ %s ~ ~  %s _______ \n", EARTH, MARS, JUPITER, SATURN);
    printf("              ~  ~ ~ ~ ~ ~|\n");
    printf("                  ░░░░░░░░░░\n");
    printf("                ~ ~  %s ~ ~ ~\n", URANUS);
    printf("                ~ ~  %s ~ ~ ~\n", NEPTUNE);
    printf("                                   🍪\n\n");
}

void rotatePlanets(int *day) {
    *day += 1;
    printf("And the planets keep spinning... Day %d\n", *day);
    if (*day % 5 == 0) {
        printf("Oh look! A comet just passed! Brace for snacks!\n");
        printf("✨✨✨ *snacksplosion* ✨✨✨\n");
    }
}

int main() {
    int day = 0;
    printf("Welcome to the Wacky Solar System Simulation!\n");
    printf("Prepare for fun, laughter and quirky orbits!\n\n");

    while (1) {
        printSolarSystem(day);
        rotatePlanets(&day);
        
        printf("Chillin' in space... Press Ctrl+C to leave this cosmic party!\n");
        sleep(2); // sleep for 2 seconds for dramatic effect
    }
    
    return 0;
}