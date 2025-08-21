//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: accurate
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

typedef struct {
    char catWord[MAX_WORD_LENGTH];
    char humanMeaning[MAX_WORD_LENGTH];
} Translation;

Translation dictionary[MAX_WORDS];
int translationCount = 0;

// Function prototypes
void addTranslation(const char *catWord, const char *humanMeaning);
void translate(const char *input);
void loadTranslations();
void displayTranslations();

int main() {
    loadTranslations();
    
    char input[MAX_WORD_LENGTH];
    
    printf("Welcome to the Cat Language Translator!\n");
    printf("Enter a cat word to translate (or 'exit' to quit):\n");

    while (1) {
        printf("> ");
        scanf("%s", input);

        if (strcmp(input, "exit") == 0) {
            break;
        }
        
        translate(input);
    }

    printf("Thank you for using the Cat Language Translator!\n");
    return 0;
}

void addTranslation(const char *catWord, const char *humanMeaning) {
    if (translationCount < MAX_WORDS) {
        strcpy(dictionary[translationCount].catWord, catWord);
        strcpy(dictionary[translationCount].humanMeaning, humanMeaning);
        translationCount++;
    } else {
        printf("Translation dictionary is full!\n");
    }
}

void loadTranslations() {
    addTranslation("meow", "I need attention!");
    addTranslation("purr", "I am content.");
    addTranslation("hiss", "Stay away!");
    addTranslation("mew", "I'm a kitten.");
    addTranslation("chirp", "I see a bird!");
    addTranslation("yowl", "I want to go outside!");
    addTranslation("scratch", "Play with me!");
    addTranslation("nuzzle", "I love you!");
    addTranslation("pounce", "I see prey!");
    addTranslation("sleep", "I'm tired.");
}

void translate(const char *input) {
    for (int i = 0; i < translationCount; i++) {
        if (strcmp(dictionary[i].catWord, input) == 0) {
            printf("%s means: %s\n", input, dictionary[i].humanMeaning);
            return;
        }
    }
    printf("%s not found in the dictionary!\n", input);
}

void displayTranslations() {
    printf("Current Translations:\n");
    for (int i = 0; i < translationCount; i++) {
        printf("%s -> %s\n", dictionary[i].catWord, dictionary[i].humanMeaning);
    }
}