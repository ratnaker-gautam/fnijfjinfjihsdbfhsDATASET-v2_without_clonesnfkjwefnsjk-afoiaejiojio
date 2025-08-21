//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_WORDS 50
#define MAX_SENTENCE 100

const char *conspiracy_theories[MAX_THEORIES] = {
    "The moon is a hollow sphere, controlled by reptilian aliens.",
    "The Illuminati sacrifices babies during their secret rituals.",
    "The government is hiding the existence of time travel.",
    "Big Pharma invented the COVID-19 pandemic to sell vaccines.",
    "Elon Musk is an alien sent to earth to prepare for invasion.",
    "The Freemasons are the true rulers of the world.",
    "The moon landing was a hoax, and NASA faked the evidence.",
    "The flat earth theory is the only truth, and the globe is a lie.",
    "The U.S. government created ISIS as a false flag operation.",
    "The Rothschilds control the world's economy and finance."
};

const char *words[MAX_WORDS] = {
    "conspiracy",
    "theory",
    "alien",
    "reptilian",
    "government",
    "Illuminati",
    "sacrifice",
    "babies",
    "secret",
    "rituals",
    "time",
    "travel",
    "Big",
    "Pharma",
    "pandemic",
    "vaccines",
    "Elon",
    "Musk",
    "alien",
    "invasion",
    "Freemasons",
    "rule",
    "world",
    "NASA",
    "hoax",
    "evidence",
    "flat",
    "earth",
    "globe",
    "lie",
    "ISIS",
    "false",
    "flag",
    "operation",
    "Rothschilds",
    "economy",
    "finance"
};

int main() {
    srand(time(NULL));
    char sentence[MAX_SENTENCE];
    int num_theories = sizeof(conspiracy_theories) / sizeof(char *);
    int num_words = sizeof(words) / sizeof(char *);
    int num_sentence_words = rand() % 20 + 10;

    strcpy(sentence, conspiracy_theories[rand() % num_theories]);
    strcat(sentence, " ");

    for (int i = 0; i < num_sentence_words - 1; i++) {
        int random_index = rand() % num_words;
        strcat(sentence, words[random_index]);
        strcat(sentence, " ");
    }

    strcat(sentence, words[num_words - 1]);
    printf("%s\n", sentence);

    return 0;
}