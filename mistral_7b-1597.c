//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_THEORIES 10
#define MAX_THEORY_LEN 140
#define MAX_NAME_LEN 30

const char *conspiracy_names[] = {
    "Project Moonshadow",
    "The Octopus Initiative",
    "The Reptilian Agenda",
    "The Illuminati Consortium",
    "The Globalist Network",
    "The Grey Alien Invasion",
    "The New World Order Cabal",
    "The Deep State Collective",
    "The Shadow Government Coalition",
    "The Dark Web Syndicate"
};

const char *conspiracy_topics[] = {
    "Controlled Demolition of Iconic Structures",
    "Mind Control of World Leaders",
    "Manipulation of Financial Markets",
    "Manipulation of Climate Data",
    "Extraterrestrial Life Cover-Up",
    "Suppression of Free Energy Technologies",
    "Secret Societies and Their Agendas",
    "Mind-Bending Quantum Experiments",
    "Geoengineering and Chemtrails",
    "The Alleged Fake Moon Landing"
};

void generate_conspiracy_theory(void) {
    int name_length = rand() % (sizeof(conspiracy_names) / sizeof(*conspiracy_names)) + 1;
    int topic_length = rand() % (sizeof(conspiracy_topics) / sizeof(*conspiracy_topics)) + 1;

    char name[MAX_NAME_LEN];
    strncpy(name, conspiracy_names[rand() % NUM_THEORIES], name_length);
    name[name_length] = '\0';

    char theory[MAX_THEORY_LEN];
    snprintf(theory, sizeof(theory), "%s: %s\n", name, conspiracy_topics[rand() % NUM_THEORIES]);

    printf("%s\n", theory);
}

int main(void) {
    srand(time(NULL));

    for (size_t i = 0; i < 10; i++) {
        generate_conspiracy_theory();
    }

    return EXIT_SUCCESS;
}