//Falcon2-11B DATASET v1.0 Category: Alien Language Translator ; Style: peaceful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main() {
    char alien_text[100];
    int i, j, length, count;

    printf("Enter the alien text: ");
    fgets(alien_text, sizeof(alien_text), stdin);

    length = strlen(alien_text);
    if (length < 1) {
        printf("Sorry, no text entered.\n");
        return 1;
    }

    printf("Translating alien text...\n");

    // Convert alien text to uppercase
    for (i = 0; i < length; i++) {
        alien_text[i] = toupper(alien_text[i]);
    }

    // Reverse the alien text
    for (i = 0, j = length - 1; i < j; i++, j--) {
        char temp = alien_text[i];
        alien_text[i] = alien_text[j];
        alien_text[j] = temp;
    }

    // Count the number of vowels
    count = 0;
    for (i = 0; i < length; i++) {
        if (isalpha(alien_text[i])) {
            if (isupper(alien_text[i])) {
                if (islower(alien_text[i])) {
                    if (isalpha(alien_text[i + 1]) && (alien_text[i + 1] == 'a' || alien_text[i + 1] == 'e' || alien_text[i + 1] == 'i' || alien_text[i + 1] == 'o' || alien_text[i + 1] == 'u')) {
                        count++;
                    }
                }
            }
        }
    }

    // Print the translated text
    printf("Translated text: ");
    for (i = 0; i < length; i++) {
        if (isalpha(alien_text[i])) {
            if (isupper(alien_text[i])) {
                printf("%c", alien_text[i]);
            } else {
                printf("%c", alien_text[i]);
            }
        } else {
            printf("%c", alien_text[i]);
        }
    }
    printf("\n");

    return 0;
}