//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Array of happy conspiracy theories
char *theories[] = {
    "The world is run by a secret cabal of dancing unicorns.",
    "Aliens are secretly living among us and they love to play hide-and-seek.",
    "The moon is actually a giant cheese wheel.",
    "The government is hiding the cure for cancer because they want to keep us sick.",
    "Bigfoot is real and he's hiding in the woods because he's shy.",
    "The Loch Ness Monster is actually a giant rubber ducky.",
    "The pyramids were built by aliens using advanced technology.",
    "The Earth is flat and the edge of the world is guarded by giant penguins.",
    "The Illuminati is a real organization and they control everything.",
    "The CIA is secretly running a mind control program on the entire population.",
    "The government is planning to fake an alien invasion to scare us into giving up our freedoms.",
    "The world is going to end in 2012 because the Mayans said so.",
    "The government is using chemtrails to spray mind-control chemicals on us.",
    "The vaccines are actually designed to track us and control our thoughts.",
    "The government is planning to implant microchips in our brains.",
    "The world is a simulation and we are all just NPCs.",
    "The aliens are coming to save us from the government.",
    "The government is planning to ban all laughter.",
    "The world is actually a giant Pac-Man game and we are all just pellets.",
    "The government is using the internet to spy on us.",
    "The government is planning to replace us all with robots.",
    "The world is going to end in a giant dance party.",
    "The government is secretly planning to turn us all into zombies.",
    "The aliens are actually our future selves.",
    "The government is using the weather to control our minds.",
    "The world is actually a giant bubble and we are all just living inside it.",
    "The aliens are actually just our imagination.",
    "The government is planning to ban all music.",
    "The world is going to end in a giant sing-along.",
    "The aliens are actually just here to help us.",
    "The government is planning to ban all books.",
    "The aliens are actually just trying to make us happy.",
    "The world is actually a giant playground.",
    "The government is secretly planning to turn us all into superheroes.",
    "The world is going to end in a giant pillow fight.",
    "The aliens are actually just here to give us hugs.",
    "The government is planning to ban all rainbows.",
    "The world is actually a giant game of Monopoly.",
    "The aliens are actually just here to teach us how to dance.",
    "The government is secretly planning to turn us all into unicorns.",
    "The world is going to end in a giant dance party.",
    "The aliens are actually just here to make us laugh.",
};

// Get a random number between 0 and the size of the theories array
int get_random_number(int max) {
    srand(time(NULL));
    return rand() % max;
}

// Generate a random conspiracy theory
char *generate_theory() {
    int random_number = get_random_number(sizeof(theories) / sizeof(char *));
    return theories[random_number];
}

// Print a random conspiracy theory
void print_theory() {
    char *theory = generate_theory();
    printf("Happy conspiracy theory: %s\n", theory);
}

int main() {
    // Print 100 random conspiracy theories
    for (int i = 0; i < 100; i++) {
        print_theory();
    }

    return 0;
}