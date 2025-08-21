//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 100

const char *subjects[] = {
    "aliens", "the government", "Bigfoot", "the Illuminati", "flat earthers", 
    "time travelers", "secret societies", "Nazis on the moon", "lizard people",
    "5G technology"
};

const char *actions[] = {
    "control our thoughts", "can manipulate time", "are planting false information", 
    "are experimenting on civilians", "are hiding the cure for aging",
    "are responsible for global warming", "cause natural disasters", 
    "are recruiting through social media", "are orchestrating world events", 
    "are stealing our dreams"
};

const char *motives[] = {
    "to create a new world order", "for population control", "to harvest our dreams",
    "to distract us from the real issues", "to gain complete power",
    "for extraterrestrial domination", "to maintain their elite status", 
    "to distract us from their own nefarious deeds", "to sell us more useless products", 
    "to keep us from discovering their true plans"
};

void generate_conspiracy_theory(char *buffer) {
    int subject_index = rand() % (sizeof(subjects) / sizeof(subjects[0]));
    int action_index = rand() % (sizeof(actions) / sizeof(actions[0]));
    int motive_index = rand() % (sizeof(motives) / sizeof(motives[0]));

    sprintf(buffer, "Theory: %s %s %s.", subjects[subject_index], actions[action_index], motives[motive_index]);
}

void print_title() {
    printf("=====================================\n");
    printf("     Random Conspiracy Theory       \n");
    printf("=====================================\n");
}

int main() {
    char theory[256];
    srand(time(NULL));

    print_title();

    for (int i = 0; i < MAX_THEORIES; i++) {
        generate_conspiracy_theory(theory);
        printf("%s\n", theory);
    }

    printf("=====================================\n");
    printf("     END OF THEORIES                \n");
    printf("=====================================\n");

    return 0;
}