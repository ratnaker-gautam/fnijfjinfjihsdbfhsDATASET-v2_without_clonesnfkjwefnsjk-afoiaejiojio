//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

enum {
    CONSPIRACY_9_11 = 1,
    CONSPIRACY_MOON_LANDING,
    CONSPIRACY_ILLUMINATI,
    CONSPIRACY_CHEMTRAILS,
    CONSPIRACY_AREA_51,
    CONSPIRACY_FLAT_EARTH,
    CONSPIRACY_REPTILIANS,
    CONSPIRACY_HAARP,
    CONSPIRACY_MK_ULTRA,
    CONSPIRACY_NWO,
    CONSPIRACY_BIG_PHARMA,
    CONSPIRACY_GMO,
    CONSPIRACY_SANDY_HOOK,
    CONSPIRACY_BOSTON_BOMBING,
    CONSPIRACY_LAS_VEGAS_SHOOTING,
    CONSPIRACY_COVID_19
};

const char *conspiracy_theories[] = {
    "9/11 was an inside job",
    "The moon landing was faked",
    "The Illuminati control the world",
    "Chemtrails are poisoning us",
    "Area 51 is hiding aliens",
    "The Earth is flat",
    "Reptilians rule the world",
    "HAARP is controlling the weather",
    "MK-Ultra is still active",
    "The New World Order is coming",
    "Big Pharma is hiding cures",
    "GMOs are poisoning us",
    "Sandy Hook was a false flag",
    "The Boston Bombing was a false flag",
    "The Las Vegas Shooting was a false flag",
    "COVID-19 was created in a lab"
};

int main() {
    srand(time(NULL));
    int random_conspiracy = rand() % (sizeof(conspiracy_theories) / sizeof(conspiracy_theories[0]));

    printf("Random Conspiracy Theory: %s\n", conspiracy_theories[random_conspiracy]);

    return 0;
}