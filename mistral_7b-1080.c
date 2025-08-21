//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CONSPIRACIES 10
#define WORD_SIZE 50
#define N_LETTERS 26

const char *conspiracies[MAX_CONSPIRACIES] = {
    "The moon landing was faked!",
    "The Illuminati control the world!",
    "Bigfoot is real and lives in Area 51!",
    "The government is hiding alien technology!",
    "The Loch Ness Monster is a giant eel!",
    "Elvis is still alive!",
    "The Pyramids were built by aliens!",
    "The Illuminati use subliminal messages in music!",
    "The government is controlling the weather!",
    "The Bermuda Triangle is a portal to another dimension!"
};

const char *letters = "abcdefghijklmnopqrstuvwxyz";

void generate_conspiracy(char *conspiracy, int length) {
    int i, j, k;
    for (i = 0; i < length; i++) {
        conspiracy[i] = letters[rand() % N_LETTERS];
    }

    for (i = 0; i < length / 2; i++) {
        j = rand() % length;
        k = rand() % length;
        if (i != j && i != k && j != k) {
            swap(&conspiracy[i], &conspiracy[j]);
            swap(&conspiracy[j], &conspiracy[k]);
        }
    }
}

void swap(char *a, char *b) {
    char temp;
    temp = *a;
    *a = *b;
    *b = temp;
}

int main() {
    srand(time(NULL));
    int i, length;
    char conspiracy[WORD_SIZE];

    printf("Random Conspiracy Theory Generator\n");
    for (i = 0; i < MAX_CONSPIRACIES; i++) {
        length = rand() % (WORD_SIZE / 2) + WORD_SIZE / 4;
        generate_conspiracy(conspiracy, length);
        printf("%s %s\n", conspiracies[i], conspiracy);
    }

    return 0;
}