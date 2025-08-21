//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256
#define ALIEN_TRANSLATION_SIZE 100

typedef struct {
    char character;
    char* alienTranslation;
} AlienDictionary;

AlienDictionary dictionary[ALIEN_TRANSLATION_SIZE];

void initializeDictionary() {
    // Initialize with some sample translations
    dictionary[0] = (AlienDictionary){'A', "ZETT"};
    dictionary[1] = (AlienDictionary){'B', "QUX"};
    dictionary[2] = (AlienDictionary){'C', "FLAB"};
    dictionary[3] = (AlienDictionary){'D', "BLIP"};
    dictionary[4] = (AlienDictionary){'E', "SPROK"};
    dictionary[5] = (AlienDictionary){'F', "WIB"};
    dictionary[6] = (AlienDictionary){'G', "TIK"};
    dictionary[7] = (AlienDictionary){'H', "GLOP"};
    dictionary[8] = (AlienDictionary){'I', "NOK"};
    dictionary[9] = (AlienDictionary){'J', "FRAG"};
    dictionary[10] = (AlienDictionary){'K', "FOO"};
    dictionary[11] = (AlienDictionary){'L', "BEEP"};
    dictionary[12] = (AlienDictionary){'M', "ZOG"};
    dictionary[13] = (AlienDictionary){'N', "SHNAK"};
    dictionary[14] = (AlienDictionary){'O', "BLURP"};
    dictionary[15] = (AlienDictionary){'P', "JIBB"};
    dictionary[16] = (AlienDictionary){'Q', "FROG"};
    dictionary[17] = (AlienDictionary){'R', "WOMP"};
    dictionary[18] = (AlienDictionary){'S', "GAM"};
    dictionary[19] = (AlienDictionary){'T', "KAR"};
    dictionary[20] = (AlienDictionary){'U', "SHLUF"};
    dictionary[21] = (AlienDictionary){'V', "THAR"};
    dictionary[22] = (AlienDictionary){'W', "BOO"};
    dictionary[23] = (AlienDictionary){'X', "VIK"};
    dictionary[24] = (AlienDictionary){'Y', "QUAG"};
    dictionary[25] = (AlienDictionary){'Z', "TRON"};
}

char* translateToAlien(char inputChar) {
    for(int i = 0; i < ALIEN_TRANSLATION_SIZE; i++) {
        if(toupper(inputChar) == dictionary[i].character) {
            return dictionary[i].alienTranslation;
        }
    }
    return NULL; // Return NULL if no translation found
}

void translateStringToAlien(char* inputString) {
    char translated[MAX_LENGTH] = {0};
    char* ptr = translated;

    for(int i = 0; inputString[i] != '\0'; i++) {
        char* alienWord = translateToAlien(inputString[i]);
        if(alienWord) {
            int wordLength = strlen(alienWord);
            strcpy(ptr, alienWord);
            ptr += wordLength;
            *(ptr++) = ' '; // Add a space between translations
        } else {
            // If no translation exists, just copy the character
            *(ptr++) = inputString[i];
            *(ptr++) = ' '; // Add a space
        }
    }
    *ptr = '\0'; // Null-terminate the translated string
    printf("Translated Alien string: %s\n", translated);
}

int main() {
    char input[MAX_LENGTH];

    // Initialize the dictionary for translations
    initializeDictionary();

    printf("Welcome to the Alien Language Translator!\n");
    printf("Enter a string to translate (up to 255 characters, or type 'exit' to quit):\n");

    while(1) {
        fgets(input, sizeof(input), stdin);
        // Remove newline character
        size_t length = strlen(input);
        if(length > 0 && input[length - 1] == '\n') {
            input[length - 1] = '\0';
        }

        // Exit condition
        if(strcmp(input, "exit") == 0) {
            printf("Exiting the translator. Goodbye!\n");
            break;
        }

        translateStringToAlien(input);
    }

    return 0;
}