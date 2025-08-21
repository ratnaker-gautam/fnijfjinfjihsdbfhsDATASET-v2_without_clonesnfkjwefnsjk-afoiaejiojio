//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char letter;
    char *morse_code;
} MorseCodeEntry;

MorseCodeEntry morse_code_table[] = {
    {'A', ".-"},
    {'B', "-..."},
    {'C', "-.-."},
    {'D', "-.."},
    {'E', "."},
    {'F', "..-."},
    {'G', "--."},
    {'H', "...."},
    {'I', ".."},
    {'J', ".---"},
    {'K', "-.-"},
    {'L', ".-.."},
    {'M', "--"},
    {'N', "-."},
    {'O', "---"},
    {'P', ".--."},
    {'Q', "--.-"},
    {'R', ".-."},
    {'S', "..."},
    {'T', "-"},
    {'U', "..-"},
    {'V', "...-"},
    {'W', ".--"},
    {'X', "-..-"},
    {'Y', "-.--"},
    {'Z', "--.."},
    {'0', "-----"},
    {'1', ".----"},
    {'2', "..---"},
    {'3', "...--"},
    {'4', "....-"},
    {'5', "....."},
    {'6', "-...."},
    {'7', "--..."},
    {'8', "---.."},
    {'9', "----."},
    {'.', ".-.-.-"},
    {',', "--..--"},
    {'?', "..--.."},
    {'!', "-.-.--"},
    {'/', "-..-.--"},
    {'\'', ".----."},
    {'-', "-....-"},
    {'(', "-.--."},
    {')', "-.--.-"},
    {'&', ".-..."},
    {':', "---..."},
    {';', "-.-.-."},
    {'=', "-...-"},
    {'+', ".-.-."},
    {'_', "..--.-"},
    {'"', ".-..-.--"},
    {'$', "...-..-"},
    {'@', ".--.-."},
};

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <text_file>\n", argv[0]);
        return 1;
    }

    FILE *text_file = fopen(argv[1], "r");
    if (text_file == NULL) {
        perror("Error opening text file");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, text_file) != NULL) {
        for (int i = 0; i < strlen(line); i++) {
            char letter = line[i];
            MorseCodeEntry *entry = NULL;
            for (int j = 0; j < sizeof(morse_code_table) / sizeof(MorseCodeEntry); j++) {
                if (morse_code_table[j].letter == letter) {
                    entry = &morse_code_table[j];
                    break;
                }
            }
            if (entry == NULL) {
                continue;
            }
            printf("%s ", entry->morse_code);
        }
        printf("\n");
    }

    fclose(text_file);
    return 0;
}