//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: medieval
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_LENGTH 20

typedef struct {
    char english[MAX_LENGTH];
    char alien[MAX_LENGTH];
} Translation;

void initializeTranslations(Translation translations[]) {
    strcpy(translations[0].english, "hello");
    strcpy(translations[0].alien, "greetings_of_elders");
    
    strcpy(translations[1].english, "friend");
    strcpy(translations[1].alien, "house_of_stars");
    
    strcpy(translations[2].english, "king");
    strcpy(translations[2].alien, "ruler_of_fate");
    
    strcpy(translations[3].english, "queen");
    strcpy(translations[3].alien, "sovereign_of_moons");
    
    strcpy(translations[4].english, "battle");
    strcpy(translations[4].alien, "dance_of_blades");
    
    strcpy(translations[5].english, "magic");
    strcpy(translations[5].alien, "art_of_wonders");
    
    strcpy(translations[6].english, "love");
    strcpy(translations[6].alien, "eternal_bond");
    
    strcpy(translations[7].english, "peace");
    strcpy(translations[7].alien, "whisper_of_harmony");
    
    strcpy(translations[8].english, "dragon");
    strcpy(translations[8].alien, "wielder_of_fire");
    
    strcpy(translations[9].english, "sword");
    strcpy(translations[9].alien, "blade_of_valor");

    // Initialize to -1, indicates no translation
    for(int i = 10; i < MAX_WORDS; i++) {
        strcpy(translations[i].english, "");
        strcpy(translations[i].alien, "");
    }
}

const char* translateToAlien(const char* englishWord, Translation translations[]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(translations[i].english, englishWord) == 0) {
            return translations[i].alien;
        }
    }
    return "unknown_word";
}

void displayTranslation(const char* englishWord, const char* alienTranslation) {
    printf("Thou hath spoken: '%s', in the alien tongue it is: '%s'\n", englishWord, alienTranslation);
}

void displayMenu() {
    printf("Welcome, valiant traveler, to the Alien Language Translator!\n");
    printf("Speak thy word, and we shall unveil its hidden meaning in the mystical tongue.\n");
    printf("List of Translatable Words:\n");
    printf("1. hello\n2. friend\n3. king\n4. queen\n5. battle\n");
    printf("6. magic\n7. love\n8. peace\n9. dragon\n10. sword\n");
}

int main() {
    Translation translations[MAX_WORDS];
    initializeTranslations(translations);
    
    char input[MAX_LENGTH];
    
    displayMenu();
    
    while (1) {
        printf("\nEnter the word to translate (or type 'exit' to leave): ");
        scanf("%s", input);
        
        if (strcmp(input, "exit") == 0) {
            printf("Farewell, noble soul!\n");
            break;
        }
        
        const char* alienTranslation = translateToAlien(input, translations);
        displayTranslation(input, alienTranslation);
    }
    
    return 0;
}