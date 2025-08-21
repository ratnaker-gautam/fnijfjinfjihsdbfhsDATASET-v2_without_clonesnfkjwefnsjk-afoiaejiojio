//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A surrealist representation of alien languages using bizarre structures and whimsical names

#define MAX_WORD_LEN 50
#define MAX_TRANSACTIONS 100

typedef struct {
    char original[MAX_WORD_LEN];
    char alien[MAX_WORD_LEN];
} LanguagePair;

typedef struct {
    LanguagePair pairs[MAX_TRANSACTIONS];
    int count;
} AlienDictionary;

void initDictionary(AlienDictionary *dict) {
    dict->count = 0;
}

void addTranslation(AlienDictionary *dict, const char *word, const char *alienWord) {
    if (dict->count < MAX_TRANSACTIONS) {
        strcpy(dict->pairs[dict->count].original, word);
        strcpy(dict->pairs[dict->count].alien, alienWord);
        dict->count++;
    } else {
        printf("The dictionary is full, words dance away into oblivion.\n");
    }
}

char* translateToAlien(AlienDictionary *dict, const char *word) {
    for (int i = 0; i < dict->count; i++) {
        if (strcmp(dict->pairs[i].original, word) == 0) {
            return dict->pairs[i].alien;
        }
    }
    return "unknown cosmic utterance";
}

void printMysticalFable() {
    printf("In the land of Chimeraria, where the skies are liquid gold,\n");
    printf("the trees whisper secrets, while the rivers sing,\n");
    printf("the language is a dance; each word twirls into one another.\n");
}

void summonWords(AlienDictionary *dict) {
    addTranslation(dict, "hello", "gloob");
    addTranslation(dict, "friend", "zippity");
    addTranslation(dict, "dream", "flumberwhisk");
    addTranslation(dict, "light", "shimmerblot");
    addTranslation(dict, "water", "gloop");
    addTranslation(dict, "music", "tinkletune");
    addTranslation(dict, "moon", "floondrell");
    addTranslation(dict, "star", "winklenosphere");
    addTranslation(dict, "time", "snorflig");
    addTranslation(dict, "journey", "fiddlesticks");
}

void revealTranslations(AlienDictionary *dict) {
    printf("Translations unveiled in the twilight:\n");
    for (int i = 0; i < dict->count; i++) {
        printf("‘%s’ becomes ‘%s’ in the carapace of time.\n", dict->pairs[i].original, dict->pairs[i].alien);
    }
}

int main() {
    AlienDictionary dict;
    initDictionary(&dict);
    summonWords(&dict);
    
    printMysticalFable();
    
    revealTranslations(&dict);

    // Translating words into an alien tongue
    char input[MAX_WORD_LEN];
    printf("\nEnter a word to translate into the alien tongue (or 'exit' to leave the ethereal realm): ");
    
    while (1) {
        scanf("%s", input);
        if (strcmp(input, "exit") == 0) {
            printf("The cosmic gates shall open; the journey continues...\n");
            break;
        }
        char *translatedWord = translateToAlien(&dict, input);
        printf("In the realm of Chimeraria, ‘%s’ morphs into ‘%s’.\n", input, translatedWord);
    }

    return 0;
}