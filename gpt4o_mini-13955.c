//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 256

// A love story begins, fraught with despair and longing
typedef struct {
    char *name;
    char *text;
} Letter;

// A noble intent to calculate the checksum of the faithful letters
unsigned long calculateChecksum(char *text) {
    unsigned long sum = 0;
    
    // For each character in the text of affection
    for (int i = 0; i < strlen(text); ++i) {
        sum += (unsigned long)text[i]; // Accumulate the ASCII values
    }
    
    // Forsooth! Return only the lower 32 bits of the sum
    return sum % 0xFFFFFFFF;
}

// A function to create a sweet letter
Letter createLetter(char *name, char *text) {
    Letter letter;
    letter.name = strdup(name);
    letter.text = strdup(text);
    return letter;
}

// A function to free the allocated memory of the letter
void destroyLetter(Letter *letter) {
    free(letter->name);
    free(letter->text);
}

// The tale of Romeo and Juliet unfolds through letters
void performChecksum(Letter letter) {
    printf("To: %s\n", letter.name);
    printf("My Dearest,\n%s\n", letter.text);
    
    unsigned long checksum = calculateChecksum(letter.text);
    printf("\nChecksum of this letter: %lu\n\n", checksum);
}

int main() {
    // Sweet whispers carried across the moonlit night
    char *text1 = "O Romeo, Romeo! Wherefore art thou Romeo?";
    char *text2 = "I love thee, my dear Juliet, with all my heart.";
    
    // Romeo pens letters of passion under the stars
    Letter romeoLetter1 = createLetter("Juliet", text1);
    Letter romeoLetter2 = createLetter("Juliet", text2);
    
    // The token of love to be cherished and kept
    performChecksum(romeoLetter1);
    performChecksum(romeoLetter2);
    
    // And as the night fades, love remains eternal
    destroyLetter(&romeoLetter1);
    destroyLetter(&romeoLetter2);
    
    printf("The ledger of love is complete.\n");
    return 0;
}