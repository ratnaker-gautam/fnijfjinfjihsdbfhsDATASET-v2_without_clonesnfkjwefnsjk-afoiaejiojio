//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: rigorous
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

struct Conspiracy{
    char *name;
    char *description;
};

void generate_conspiracy(struct Conspiracy *conspiracy)
{
    int rand_index = rand() % 5;

    switch(rand_index)
    {
        case 0:
            conspiracy->name = "Moon Landing Hoax";
            conspiracy->description = "The Apollo Moon landings were faked and filmed in a Hollywood studio.";
            break;
        case 1:
            conspiracy->name = "9/11 Inside Job";
            conspiracy->description = "The September 11 attacks were orchestrated by the US government.";
            break;
        case 2:
            conspiracy->name = "Flat Earth";
            conspiracy->description = "The Earth is flat and all evidence to the contrary is a hoax.";
            break;
        case 3:
            conspiracy->name = "Lizard People";
            conspiracy->description = "Shape-shifting reptilian aliens control world politics and society.";
            break;
        case 4:
            conspiracy->name = "Chemtrails";
            conspiracy->description = "The trails left behind by aircraft are actually chemicals being sprayed into the atmosphere for nefarious purposes.";
            break;
    }
}

int main()
{
    srand(time(NULL));

    struct Conspiracy conspiracy;
    generate_conspiracy(&conspiracy);

    printf("Conspiracy Theory: %s\n", conspiracy.name);
    printf("Description: %s\n", conspiracy.description);

    return 0;
}