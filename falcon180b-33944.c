//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

//Struct to store words in the alien language
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} Word;

//Function to initialize the alien language
void initAlienLanguage() {
    srand(time(NULL));
    Word alienWords[MAX_WORDS];
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        alienWords[i].word[0] = '\0';
        alienWords[i].frequency = rand() % 100;
    }
    printf("Alien Language Initialized:\n");
    int j = 0;
    while (j < MAX_WORDS) {
        printf("%s - %d\n", alienWords[j].word, alienWords[j].frequency);
        j++;
    }
}

//Function to translate from English to the alien language
void translateEnglishToAlien(char* englishText) {
    int i, j;
    Word alienWords[MAX_WORDS];
    initAlienLanguage();
    char* token = strtok(englishText, " ");
    while (token!= NULL) {
        int found = 0;
        for (i = 0; i < MAX_WORDS; i++) {
            if (strcmp(token, alienWords[i].word) == 0) {
                found = 1;
                break;
            }
        }
        if (found == 0) {
            //Word not found in alien language, add it
            strcpy(alienWords[MAX_WORDS-1].word, token);
            alienWords[MAX_WORDS-1].frequency = rand() % 100;
        }
        token = strtok(NULL, " ");
    }
    printf("Alien Language Translation:\n");
    for (i = 0; i < MAX_WORDS; i++) {
        if (alienWords[i].word[0]!= '\0') {
            printf("%s - %d\n", alienWords[i].word, alienWords[i].frequency);
        }
    }
}

int main() {
    char englishText[1000];
    printf("Enter English Text:\n");
    fgets(englishText, 1000, stdin);
    translateEnglishToAlien(englishText);
    return 0;
}