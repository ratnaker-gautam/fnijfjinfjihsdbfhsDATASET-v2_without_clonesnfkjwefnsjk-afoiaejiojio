//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CHAR 256
#define MAX_KEYWORD_LEN 10
#define MAX_TEXT_LEN 1000

// Function to calculate frequency of characters in a string
void calculateFrequency(const char *str, int freq[MAX_CHAR]) {
    int i;
    for (i = 0; i < MAX_CHAR; i++) {
        freq[i] = 0;
    }

    int len = strlen(str);
    for (int j = 0; j < len; j++) {
        if (isalpha(str[j])) {
            freq[(int)tolower(str[j])]++;
        }
    }
}

// Function to perform frequency-based keyword substitution
void performSubstitution(const char *keyword, int freq[MAX_CHAR], char *encryptedText) {
    int i, j, temp;
    for (i = 0; i < strlen(keyword); i++) {
        if (isalpha(keyword[i])) {
            j = (int)tolower(keyword[i]);
            if (j < MAX_CHAR) {
                temp = encryptedText[i];
                encryptedText[i] = keyword[i];
                encryptedText[strlen(keyword) + i] = (char)temp;

                freq[j] = -freq[j]; // Invert the frequency of the keyword character
            }
        }
    }

    int textLen = strlen(encryptedText);
    for (i = strlen(keyword); i < textLen; i++) {
        j = encryptedText[i - strlen(keyword)] - 'a';
        if (j >= 0 && j < MAX_CHAR) {
            encryptedText[i] = freq[j] > 0 ? (char)(encryptedText[i] + 1) : (char)(encryptedText[i] - 1);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <keyword> <text>\n", argv[0]);
        return 1;
    }

    char *keyword = argv[1];
    char *text = argv[2];

    int freq[MAX_CHAR] = {0};
    calculateFrequency(keyword, freq);

    int textLen = strlen(text);
    char encryptedText[textLen + strlen(keyword)];
    strcpy(encryptedText, text);

    performSubstitution(keyword, freq, encryptedText);

    printf("Encrypted text: %s\n", encryptedText);

    return 0;
}