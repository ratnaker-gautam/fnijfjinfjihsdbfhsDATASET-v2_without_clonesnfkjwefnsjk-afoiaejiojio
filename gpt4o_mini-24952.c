//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_SENTENCES 5
#define MAX_LENGTH 256

typedef struct {
    char *themes[MAX_THEORIES];
    char *actors[MAX_THEORIES];
    char *events[MAX_THEORIES];
    char *locations[MAX_THEORIES];
    char *conclusions[MAX_THEORIES];
} ConspiracyTheoryDatabase;

void populate_database(ConspiracyTheoryDatabase *db) {
    db->themes[0] = "aliens";
    db->themes[1] = "government surveillance";
    db->themes[2] = "time travel";
    db->themes[3] = "mind control";
    db->themes[4] = "Bigfoot";
    db->themes[5] = "illuminati";
    db->themes[6] = "flat earth";
    db->themes[7] = "secret societies";
    db->themes[8] = "meddling celebrities";
    db->themes[9] = "end of times";

    db->actors[0] = "the CIA";
    db->actors[1] = "aliens from Zeta Reticuli";
    db->actors[2] = "the royal family";
    db->actors[3] = "scientists from NASA";
    db->actors[4] = "dodgy politicians";
    db->actors[5] = "a rogue faction of the military";
    db->actors[6] = "celebrity influencers";
    db->actors[7] = "global bankers";
    db->actors[8] = "ancient extraterrestrials";
    db->actors[9] = "the ghost of Nikola Tesla";

    db->events[0] = "the moon landing";
    db->events[1] = "the Roswell incident";
    db->events[2] = "the assassination of JFK";
    db->events[3] = "the fall of the Berlin Wall";
    db->events[4] = "the COVID-19 outbreak";
    db->events[5] = "9/11 attacks";
    db->events[6] = "the election of 2020";
    db->events[7] = "the invention of the internet";
    db->events[8] = "the mass protests of 2021";
    db->events[9] = "the launch of the first robot on Mars";

    db->locations[0] = "a hidden base in Area 51";
    db->locations[1] = "the Bermuda Triangle";
    db->locations[2] = "the moon";
    db->locations[3] = "a secret bunker in the Arctic";
    db->locations[4] = "a remote island";
    db->locations[5] = "the White House basement";
    db->locations[6] = "an underground city";
    db->locations[7] = "a corporate headquarters";
    db->locations[8] = "the Vatican archives";
    db->locations[9] = "the bottom of the Mariana Trench";

    db->conclusions[0] = "to control the world’s population.";
    db->conclusions[1] = "to divert attention from the real issues.";
    db->conclusions[2] = "to gain secret technology.";
    db->conclusions[3] = "as part of a ritual sacrifice.";
    db->conclusions[4] = "to establish a new world order.";
    db->conclusions[5] = "to manipulate the stock market.";
    db->conclusions[6] = "to create a one-world government.";
    db->conclusions[7] = "to keep humanity subdued.";
    db->conclusions[8] = "to hide the existence of parallel dimensions.";
    db->conclusions[9] = "to prevent the truth from coming out.";

}

char* generate_conspiracy_theory(ConspiracyTheoryDatabase *db) {
    static char theory[MAX_LENGTH];
    int theme_index, actor_index, event_index, location_index, conclusion_index;

    // Seed random number generator
    srand(time(0));

    // Randomly select elements from the database
    theme_index = rand() % MAX_THEORIES;
    actor_index = rand() % MAX_THEORIES;
    event_index = rand() % MAX_THEORIES;
    location_index = rand() % MAX_THEORIES;
    conclusion_index = rand() % MAX_THEORIES;

    // Create the conspiracy theory string
    snprintf(theory, sizeof(theory), 
             "The theory states that %s are behind %s that occurred at %s %s", 
             db->actors[actor_index], 
             db->events[event_index], 
             db->locations[location_index], 
             db->conclusions[conclusion_index]);

    return theory;
}

int main() {
    ConspiracyTheoryDatabase db;
    char *theory;

    // Populate the database
    populate_database(&db);

    // Generate and print conspiracy theories
    for (int i = 0; i < 5; i++) {
        theory = generate_conspiracy_theory(&db);
        printf("Conspiracy Theory %d: %s\n", i + 1, theory);
    }

    return 0;
}