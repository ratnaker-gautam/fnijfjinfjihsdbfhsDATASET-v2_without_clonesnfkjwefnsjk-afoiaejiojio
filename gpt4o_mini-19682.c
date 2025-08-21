//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LEN 256

void concatenateLoveNotes(char *dest, const char *note1, const char *note2) {
    strcat(dest, note1);
    strcat(dest, " ");
    strcat(dest, note2);
}

void beautifyLoveLetter(char *letter) {
    char *temp = (char *)malloc(strlen(letter) + 1);
    int i = 0, j = 0;

    while (letter[i] != '\0') {
        if (letter[i] == 'a') {
            temp[j++] = '@';
        } else if (letter[i] == 'e') {
            temp[j++] = '3';
        } else if (letter[i] == 'o') {
            temp[j++] = '0';
        } else {
            temp[j++] = letter[i];
        }
        i++;
    }
    temp[j] = '\0';
    strcpy(letter, temp);
    free(temp);
}

void signLoveLetter(char *letter, const char *signOff) {
    strcat(letter, "\n\nWith all my heart,");
    strcat(letter, "\n");
    strcat(letter, signOff);
}

int main() {
    char loveNote1[MAX_LEN] = "You are the sun";
    char loveNote2[MAX_LEN] = "that brightens my day.";

    // Step 1: Create the Love Letter
    char loveLetter[MAX_LEN] = "";
    concatenateLoveNotes(loveLetter, loveNote1, loveNote2);

    // Step 2: Adding more romantic phrases
    char additionalNote[MAX_LEN] = "Your laughter is music";
    concatenateLoveNotes(loveLetter, loveLetter, additionalNote);
    
    strcpy(additionalNote, "to my soul and a dance to my heart.");
    concatenateLoveNotes(loveLetter, loveLetter, additionalNote);
    
    // Step 3: Beautifying the love letter
    beautifyLoveLetter(loveLetter);

    // Step 4: Signing the letter
    signLoveLetter(loveLetter, "Your one and only,");
    
    // Display the love letter
    printf("=== A Romantic Love Letter ===\n\n");
    printf("%s\n", loveLetter);
    
    // Close with a sweet message
    printf("\nMay our love continue to flourish like the stars in the night sky.\n");
    
    return 0;
}