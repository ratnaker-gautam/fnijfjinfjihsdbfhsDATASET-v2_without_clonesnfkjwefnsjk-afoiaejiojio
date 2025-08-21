//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

char *words[MAX_WORDS];
int num_words;

void init_words() {
    char *conspiracy_theories[] = {
        "Aliens",
        "Bigfoot",
        "Chemtrails",
        "Flat Earth",
        "Illuminati",
        "Lizard People",
        "Moon Landing Hoax",
        "New World Order",
        "Reptilians",
        "9/11 Inside Job",
        "Area 51",
        "Bermuda Triangle",
        "Crop Circles",
        "Dulce Base",
        "Elvis Presley Alive",
        "Fake News",
        "Grays",
        "Haarp",
        "JFK Assassination",
        "Kubrick Moon Landing",
        "Loch Ness Monster",
        "MK Ultra",
        "Nibiru",
        "Obama Birth Certificate",
        "Philadelphia Experiment",
        "QAnon",
        "Roswell UFO Incident",
        "Sandy Hook Hoax",
        "Tupac Shakur Alive",
        "Underground Cities",
        "Vaccine Conspiracy",
        "War of the Worlds Hoax",
        "X-Files",
        "Yeti",
        "Zeitgeist"
    };

    for (int i = 0; i < sizeof(conspiracy_theories) / sizeof(char *); i++) {
        words[num_words++] = strdup(conspiracy_theories[i]);
    }
}

void generate_theory() {
    int theory_length = rand() % 10 + 1;
    char theory[theory_length + 1];
    theory[theory_length] = '\0';

    for (int i = 0; i < theory_length; i++) {
        int word_index = rand() % num_words;
        strncat(theory, words[word_index], theory_length - i - 1);
        i += strlen(words[word_index]) - 1;
    }

    printf("Theory: %s\n", theory);
}

int main() {
    srand(time(NULL));
    init_words();

    while (1) {
        generate_theory();
    }

    return 0;
}