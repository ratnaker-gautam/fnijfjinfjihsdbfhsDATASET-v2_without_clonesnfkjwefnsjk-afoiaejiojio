//Falcon-180B DATASET v1.0 Category: Text to Morse code conversion ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

struct MorseCode {
    char letter;
    char code[MAX_LENGTH];
};

void initMorseCodeTable(struct MorseCode table[]);
int getMorseCodeLength(char code[]);
void convertToMorseCode(char input[], char output[]);

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];

    printf("Enter the text to convert to Morse code: ");
    fgets(input, MAX_LENGTH, stdin);

    convertToMorseCode(input, output);

    printf("Morse Code: %s\n", output);

    return 0;
}

void initMorseCodeTable(struct MorseCode table[]) {
    int i = 0;

    table[i].letter = 'A';
    strcpy(table[i].code, ".-");
    i++;

    table[i].letter = 'B';
    strcpy(table[i].code, "-...");
    i++;

    // Add more letters and their Morse code representations here

    table[i].letter = 'Z';
    strcpy(table[i].code, "--..");
    i++;

    table[i].letter = '0';
    strcpy(table[i].code, "-----");
    i++;

    table[i].letter = '1';
    strcpy(table[i].code, ".----");
    i++;

    // Add more digits and their Morse code representations here

    table[i].letter = '\0';
}

int getMorseCodeLength(char code[]) {
    int length = 0;

    while (code[length]!= '\0') {
        length++;
    }

    return length;
}

void convertToMorseCode(char input[], char output[]) {
    int inputLength = strlen(input);
    int outputLength = 0;
    struct MorseCode table[26 + 10]; // Assuming only uppercase letters and digits

    initMorseCodeTable(table);

    for (int i = 0; i < inputLength; i++) {
        if (isalpha(input[i])) {
            char letter = toupper(input[i]);

            for (int j = 0; j < 26; j++) {
                if (table[j].letter == letter) {
                    strcat(output, table[j].code);
                    outputLength += getMorseCodeLength(table[j].code);
                    break;
                }
            }
        } else if (isdigit(input[i])) {
            char digit = input[i];

            for (int j = 26; j < 36; j++) {
                if (table[j].letter == digit) {
                    strcat(output, table[j].code);
                    outputLength += getMorseCodeLength(table[j].code);
                    break;
                }
            }
        } else {
            strcat(output, "/");
            outputLength += 1;
        }
    }

    output[outputLength] = '\0';
}