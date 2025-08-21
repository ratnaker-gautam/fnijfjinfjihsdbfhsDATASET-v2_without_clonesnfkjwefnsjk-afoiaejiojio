//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define MAX_SENTENCE_LENGTH 20

char *words[MAX_WORDS] = {
    "government",
    "illuminati",
    "reptilians",
    "chemtrails",
    "lizard people",
    "9/11",
    "moon landing",
    "JFK assassination",
    "haarp",
    "flat earth",
    "climate change hoax",
    "vaccines",
    "covid-19",
    "5G",
    "deep state",
    "new world order",
    "false flag",
    "secret societies",
    "mind control",
    "MK Ultra"
};

void generate_sentence(char sentence[MAX_SENTENCE_LENGTH]) {
    int length = rand() % MAX_SENTENCE_LENGTH + 1;
    for (int i = 0; i < length; i++) {
        int word_index = rand() % MAX_WORDS;
        strcat(sentence, words[word_index]);
        if (i < length - 1) {
            strcat(sentence, " ");
        }
    }
    strcat(sentence, ".");
}

int main() {
    srand(time(0));

    int num_sentences = rand() % 10 + 1;

    for (int i = 0; i < num_sentences; i++) {
        char sentence[MAX_SENTENCE_LENGTH];
        generate_sentence(sentence);
        printf("%s\n", sentence);
    }

    return 0;
}