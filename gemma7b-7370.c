//Gemma-7B DATASET v1.0 Category: Alien Language Translator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>

#define MAX_WORDS 10

typedef struct AlienWord {
    char *word;
    struct AlienWord *next;
} AlienWord;

AlienWord *alienWordHead = NULL;

void addAlienWord(char *word) {
    AlienWord *newWord = malloc(sizeof(AlienWord));
    newWord->word = strdup(word);
    newWord->next = NULL;

    if (alienWordHead == NULL) {
        alienWordHead = newWord;
    } else {
        AlienWord *tempWord = alienWordHead;
        while (tempWord->next) {
            tempWord = tempWord->next;
        }
        tempWord->next = newWord;
    }
}

char *translateAlienWord(char *alienWord) {
    char *translatedWord = malloc(MAX_WORDS * sizeof(char));

    for (int i = 0; alienWord[i] != '\0'; i++) {
        switch (alienWord[i]) {
            case 'a':
                translatedWord[i] = 'a';
                break;
            case 'b':
                translatedWord[i] = 'b';
                break;
            case 'c':
                translatedWord[i] = 'c';
                break;
            case 'd':
                translatedWord[i] = 'd';
                break;
            case 'e':
                translatedWord[i] = 'e';
                break;
            case 'f':
                translatedWord[i] = 'f';
                break;
            case 'g':
                translatedWord[i] = 'g';
                break;
            case 'h':
                translatedWord[i] = 'h';
                break;
            case 'i':
                translatedWord[i] = 'i';
                break;
            case 'j':
                translatedWord[i] = 'j';
                break;
            case 'k':
                translatedWord[i] = 'k';
                break;
            case 'l':
                translatedWord[i] = 'l';
                break;
            case 'm':
                translatedWord[i] = 'm';
                break;
            case 'n':
                translatedWord[i] = 'n';
                break;
            case 'o':
                translatedWord[i] = 'o';
                break;
            case 'p':
                translatedWord[i] = 'p';
                break;
            case 'q':
                translatedWord[i] = 'q';
                break;
            case 'r':
                translatedWord[i] = 'r';
                break;
            case 's':
                translatedWord[i] = 's';
                break;
            case 't':
                translatedWord[i] = 't';
                break;
            case 'u':
                translatedWord[i] = 'u';
                break;
            case 'v':
                translatedWord[i] = 'v';
                break;
            case 'w':
                translatedWord[i] = 'w';
                break;
            case 'x':
                translatedWord[i] = 'x';
                break;
            case 'y':
                translatedWord[i] = 'y';
                break;
            case 'z':
                translatedWord[i] = 'z';
                break;
            default:
                translatedWord[i] = alienWord[i];
                break;
        }
    }

    translatedWord[MAX_WORDS - 1] = '\0';

    return translatedWord;
}

int main() {
    addAlienWord("Tr'x'zt");
    addAlienWord("Kl'ng't");
    addAlienWord("Zork'z");

    char *alienWord = translateAlienWord("Tr'x'zt");
    printf("%s\n", alienWord);

    free(alienWord);

    return 0;
}