//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// A poetic character struct to hold the essences of our story
typedef struct {
    char name[15];
    char message[MAX_LENGTH];
} Character;

// A function to trim spaces and convert string to lower case
void prepareString(char *str) {
    char temp[MAX_LENGTH];
    int j = 0;
    
    // Remove spaces and convert to lowercase
    for (int i = 0; str[i]; i++) {
        if (!isspace(str[i])) {
            temp[j++] = tolower(str[i]);
        }
    }
    temp[j] = '\0'; // Null-terminate
    strcpy(str, temp); // Copy back to original
}

// A function to check if the string is a palindrome
int isPalindrome(const char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - i - 1]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // It is a palindrome
}

// A function to narrate the tale of Romeo and Juliet
void narrateTale() {
    printf("In fair Verona, where we lay our scene,\n");
    printf("Two star-crossed lovers, forever unseen.\n");
    printf("As love blooms, their hearts intertwine,\n");
    printf("But tragedy looms, crossing passion’s line.\n");
    printf("\nA tale of words, let us now begin,\n");
    printf("A challenge awaits—a test to spin.\n");
    printf("For words, they may twist, they may turn,\n");
    printf("Yet in hearts, the fire of love still burns.\n");
}

// Main function orchestrating the grand play
int main() {
    Character romeo = {"Romeo", "To be or not to be, that is the question."};
    Character juliet = {"Juliet", "A rose by any other name would smell as sweet."};

    // Start the play, dear audience, gather 'round
    narrateTale();

    // Enter the realm of palindrome
    printf("\nOh sweet words, let us find if they reflect,\n");
    printf("Dear characters, what do you intersect?\n");
    
    // Romeo's words
    printf("\nRomeo's words whisper softly:\n");
    printf("\"%s\"\n", romeo.message);
    
    // Prepare Romeo's message
    char romeoMessage[MAX_LENGTH];
    strcpy(romeoMessage, romeo.message);
    prepareString(romeoMessage);

    // Check if Romeo's words are a palindrome
    if (isPalindrome(romeoMessage)) {
        printf("Alas! Romeo’s words are a palindrome, such delight!\n");
    } else {
        printf("Alas! Romeo’s words do not reflect, they take flight!\n");
    }
    
    // Enter Juliet's heart
    printf("\nJuliet’s words rise like a moonlit tide:\n");
    printf("\"%s\"\n", juliet.message);
    
    // Prepare Juliet's message
    char julietMessage[MAX_LENGTH];
    strcpy(julietMessage, juliet.message);
    prepareString(julietMessage);

    // Check if Juliet's words are a palindrome
    if (isPalindrome(julietMessage)) {
        printf("Oh! Juliet’s words are a palindrome, such grace!\n");
    } else {
        printf("Oh! Juliet’s words do not reflect, they leave no trace!\n");
    }

    // Together they unite
    printf("\nTogether they speak in the language of love,\n");
    printf("But their fate, guided by the stars above.\n");
    
    // A gracious end to our tale
    printf("\nThis tale of love ends with a rhyme,\n");
    printf("Dear audience, remember this story through time.\n");
    
    return 0;
}