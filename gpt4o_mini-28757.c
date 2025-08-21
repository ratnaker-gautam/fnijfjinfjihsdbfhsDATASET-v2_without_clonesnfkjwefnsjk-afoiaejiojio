//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CONSPIRACIES 10
#define NUM_ELEMENTS 5

const char *conspiracy_bases[] = {
    "The moon landing was staged by ",
    "Aliens are controlling the weather through ",
    "The government is hiding the truth about ",
    "Global warming is a cover-up for ",
    "Lizard people are replacing world leaders with ",
    "Vaccines contain microchips used for ",
    "Time travelers are influencing history by ",
    "Big Foot is actually the result of ",
    "The Bermuda Triangle is linked to ",
    "The earth is flat because of a conspiracy involving "
};

const char *elements[] = {
    "secret military bases",
    "mind control experiments",
    "the Illuminati",
    "an ancient alien civilization",
    "the lost city of Atlantis"
};

const char *characters[] = {
    "NASA",
    "Hollywood elites",
    "corporate giants",
    "the United Nations",
    "scientists disguised as regular citizens"
};

const char *locations[] = {
    "Area 51",
    "the North Pole",
    "the depths of the ocean",
    "Mount Everest",
    "a hidden underground bunker"
};

void generate_conspiracy() {
    int base_index = rand() % NUM_CONSPIRACIES;
    int element_index = rand() % NUM_ELEMENTS;
    int character_index = rand() % NUM_ELEMENTS;
    int location_index = rand() % NUM_ELEMENTS;

    printf("%s%s and wants to keep it secret from %s at %s.\n",
           conspiracy_bases[base_index],
           elements[element_index],
           characters[character_index],
           locations[location_index]);
}

int main() {
    srand(time(NULL));
    
    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    
    for (int i = 0; i < 5; i++) {
        generate_conspiracy();
    }

    return 0;
}