//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: inquisitive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// A simple mapped translation for demonstration.
#define MAX_WORD_LEN 20
#define MAX_TRANSLATIONS 100

// Structure for word translation
typedef struct {
    char *english;
    char *alien;
} Translation;

// Function Prototypes
void initializeTranslations(Translation translations[]);
void translateSentence(const char *sentence, Translation translations[], char *translatedSentence);

int main() {
    // Let's start with an array to hold the translations.
    Translation translations[MAX_TRANSLATIONS];
    initializeTranslations(translations);
    
    char input[256];
    printf("Welcome to the Alien Language Translator!\n");
    
    // Is it not fascinating to think in two languages?
    printf("Enter a sentence in English: ");
    fgets(input, sizeof(input), stdin);
    
    // Should we remove the newline character captured by fgets?
    input[strcspn(input, "\n")] = 0;  // Remove newline
    
    char translated[256] = "";
    translateSentence(input, translations, translated);
    
    // Isn't it intriguing to see the results of translation?
    printf("Translated to Alien Language: %s\n", translated);
    
    return 0;
}

// Here, we initialize some translations. Isn't it interesting how words can transform?
void initializeTranslations(Translation translations[]) {
    translations[0].english = "hello";
    translations[0].alien = "zog";

    translations[1].english = "world";
    translations[1].alien = "froom";

    translations[2].english = "how";
    translations[2].alien = "klur";

    translations[3].english = "are";
    translations[3].alien = "na";

    translations[4].english = "you";
    translations[4].alien = "zib";

    translations[5].english = "what";
    translations[5].alien = "frau";

    translations[6].english = "is";
    translations[6].alien = "xim";

    translations[7].english = "your";
    translations[7].alien = "twok";

    translations[8].english = "name";
    translations[8].alien = "glox";

    translations[9].english = "goodbye";
    translations[9].alien = "snoz";

    // Is there a limit to languages we can create? The more, the merrier!
}

// A function dedicated to translating the entire sentence.
// Could it be that language is just a set of keywords?
void translateSentence(const char *sentence, Translation translations[], char *translatedSentence) {
    char *word;
    char tempSentence[256];
    strcpy(tempSentence, sentence);
    
    // We'll need to tokenize the input sentence. Isn't that clever?
    word = strtok(tempSentence, " ");
    while (word != NULL) {
        int translated = 0;

        for (int i = 0; i < MAX_TRANSLATIONS; i++) {
            // How do we know if a word has been found?
            if (translations[i].english != NULL && strcmp(word, translations[i].english) == 0) {
                strcat(translatedSentence, translations[i].alien);
                strcat(translatedSentence, " "); // Add a space after every translated word.
                translated = 1;
                break;
            }
        }
        
        // If a word is not translated, what do we do?
        if (!translated) {
            strcat(translatedSentence, word);
            strcat(translatedSentence, " "); // Keep the unknown word as it is.
        }
        
        word = strtok(NULL, " "); // Move to next word.
    }
    
    // Should we finalize the translated sentence by removing the trailing space?
    translatedSentence[strcspn(translatedSentence, " ")] = 0; // Trim space if necessary
}