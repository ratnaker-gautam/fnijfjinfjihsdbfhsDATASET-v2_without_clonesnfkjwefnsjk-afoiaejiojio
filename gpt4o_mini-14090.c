//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 100

void countVowels(const char *str, int *vowelCount);
void reverseString(const char *str, char *reversed);
void screamString(const char *str, char *screamed);

int main() {
    char input[MAX_LEN];
    char reversed[MAX_LEN];
    char screamed[MAX_LEN];
    int vowels[5] = {0};  // For a, e, i, o, u

    printf("Welcome to the String Manipulation Funhouse!\n");
    printf("Please enter a phrase (up to 100 characters): ");
    fgets(input, sizeof(input), stdin);

    // Remove the newline character from input
    input[strcspn(input, "\n")] = 0;

    // Counting vowels
    countVowels(input, vowels);
    
    // Reversing the string
    reverseString(input, reversed);

    // Scream the string
    screamString(input, screamed);

    // Let's display all results
    printf("\nYou've entered: \"%s\"\n", input);
    printf("Here are the vowel counts:\n");
    printf("A/a: %d, E/e: %d, I/i: %d, O/o: %d, U/u: %d\n", 
           vowels[0], vowels[1], vowels[2], vowels[3], vowels[4]);
    printf("Reversed string: \"%s\"\n", reversed);
    printf("Screamed string: \"%s\"\n", screamed);
    
    printf("Thanks for playing! Have a bright day!\n");
    return 0;
}

void countVowels(const char *str, int *vowelCount) {
    const char *ptr = str;
    while (*ptr != '\0') {
        switch(tolower(*ptr)) {
            case 'a': vowelCount[0]++; break;
            case 'e': vowelCount[1]++; break;
            case 'i': vowelCount[2]++; break;
            case 'o': vowelCount[3]++; break;
            case 'u': vowelCount[4]++; break;
            default: break; // No action for non-vowel characters
        }
        ptr++;
    }
}

void reverseString(const char *str, char *reversed) {
    int length = strlen(str);
    for (int i = 0; i < length; i++) {
        reversed[i] = str[length - i - 1];
    }
    reversed[length] = '\0'; // Null terminate the reversed string
}

void screamString(const char *str, char *screamed) {
    int i = 0;
    while (str[i] != '\0') {
        screamed[i] = toupper(str[i]);
        i++;
    }
    screamed[i] = '\0'; // Null terminate the screamed string
}