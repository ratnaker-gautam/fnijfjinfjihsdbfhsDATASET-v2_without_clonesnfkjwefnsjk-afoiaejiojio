//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>

#define MAX_INPUT 256
#define MAX_TRANSLATIONS 10

typedef struct {
    char* english;
    char* catLanguage;
} Translation;

Translation translations[MAX_TRANSLATIONS] = {
    {"hello", "meow"},
    {"friend", "pawde"},
    {"love", "purrs"},
    {"food", "snackaroo"},
    {"play", "chase the string"},
    {"sleep", "nap time"},
    {"sad", "whisker woes"},
    {"happy", "tail high"},
    {"help", "nip me!"},
    {"bye", "pounce away"}
};

void displayInstructions() {
    printf("==== C Cat Language Translator ====\n");
    printf("In this realm of feline delight,\n");
    printf("Thou shalt speak, and the Cats shall take flight.\n");
    printf("Simply type thy phrase, and I shall translate\n");
    printf("Into a language for cats — how great!\n\n");
    printf("Enter 'exit' to leave this merry scene.\n\n");
}

char* translateToCatLanguage(char* input) {
    for (int i = 0; i < MAX_TRANSLATIONS; i++) {
        if (strcmp(translations[i].english, input) == 0) {
            return translations[i].catLanguage;
        }
    }
    return "Meow, I know not this tongue!";
}

int main() {
    char input[MAX_INPUT];

    displayInstructions();

    while (1) {
        printf("Thou hast but to speak: ");
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "exit") == 0) {
            printf("Farewell, dear friend, until we meet again! Pounce away!\n");
            break;
        }

        char* translation = translateToCatLanguage(input);
        printf("In Cat Language, 'tis thus: %s\n", translation);
    }
    
    return 0;
}