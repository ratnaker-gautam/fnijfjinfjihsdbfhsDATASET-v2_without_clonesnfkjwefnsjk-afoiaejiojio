//Gemma-7B DATASET v1.0 Category: Text to Morse code conversion ; Style: future-proof
#include <stdio.h>
#include <string.h>

#define MAX_Morse_CODE_LENGTH 20

typedef struct MorseCodeEntry {
    char letter;
    char* code;
} MorseCodeEntry;

MorseCodeEntry morse_code_table[] = {
    {'a', "-.-"},
    {'b', "-.."},
    {'c', ".---"},
    {'d', "..--"},
    {'e', "."},
    {'f', "..-."},
    {'g', "--."},
    {'h', "...."},
    {'i', ".."},
    {'j', ".---"},
    {'k', "-.."},
    {'l', ".-.."},
    {'m', "--"},
    {'n', "-."},
    {'o', "---"},
    {'p', ".--"},
    {'q', "--.-"},
    {'r', ".-"},
    {'s', "..."},
    {'t', "-"},
    {'u', "..-"},
    {'v', "...-"},
    {'w', ".--"},
    {'x', "-..-"},
    {'y', "--.."},
    {'z', "----"}
};

int main() {
    char text[] = "Hello, world!";

    for (int i = 0; text[i] != '\0'; i++) {
        char letter = text[i];

        MorseCodeEntry* entry = NULL;
        for (int j = 0; j < MAX_Morse_CODE_LENGTH; j++) {
            if (morse_code_table[j].letter == letter) {
                entry = &morse_code_table[j];
                break;
            }
        }

        if (entry) {
            printf("%s ", entry->code);
        } else {
            printf("Unknown character: %c ", letter);
        }
    }

    printf("\n");

    return 0;
}