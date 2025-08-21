//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: medieval
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PHRASES 10
#define PHRASE_LENGTH 50

typedef struct {
    char catSound[PHRASE_LENGTH];
    char englishMeaning[PHRASE_LENGTH];
} Translation;

void initializeTranslations(Translation *translations) {
    strcpy(translations[0].catSound, "meow");
    strcpy(translations[0].englishMeaning, "hello");
    
    strcpy(translations[1].catSound, "purr");
    strcpy(translations[1].englishMeaning, "I am content");
    
    strcpy(translations[2].catSound, "hiss");
    strcpy(translations[2].englishMeaning, "stay away");
    
    strcpy(translations[3].catSound, "mew");
    strcpy(translations[3].englishMeaning, "I need help");
    
    strcpy(translations[4].catSound, "yowl");
    strcpy(translations[4].englishMeaning, "I am hungry");
    
    strcpy(translations[5].catSound, "chirp");
    strcpy(translations[5].englishMeaning, "I am curious");
    
    strcpy(translations[6].catSound, "growl");
    strcpy(translations[6].englishMeaning, "I am angry");
    
    strcpy(translations[7].catSound, "blep");
    strcpy(translations[7].englishMeaning, "I am playful");
    
    strcpy(translations[8].catSound, "trill");
    strcpy(translations[8].englishMeaning, "I am affectionate");
    
    strcpy(translations[9].catSound, "snore");
    strcpy(translations[9].englishMeaning, "I am sleepy");
}

void translateCatSound(Translation *translations, int numTranslations) {
    char input[PHRASE_LENGTH];
    printf("Speak thy Cat Language (type 'exit' to leave): \n");

    while (1) {
        printf("> ");
        fgets(input, PHRASE_LENGTH, stdin);
        input[strcspn(input, "\n")] = 0;  // Remove trailing newline

        if (strcmp(input, "exit") == 0) {
            printf("Farewell, beloved translator!\n");
            break;
        }

        int found = 0;
        for (int i = 0; i < numTranslations; i++) {
            if (strcmp(input, translations[i].catSound) == 0) {
                printf("In English, it meaneth: %s\n", translations[i].englishMeaning);
                found = 1;
                break;
            }
        }
        
        if (!found) {
            printf("Alas! I cannot understand this sound.\n");
        }
    }
}

int main() {
    Translation translations[MAX_PHRASES];
    initializeTranslations(translations);
    
    printf("Welcome to the Cat Language Translator, noble friend!\n");
    translateCatSound(translations, MAX_PHRASES);
    
    return 0;
}