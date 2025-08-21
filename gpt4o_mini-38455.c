//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: surrealist
#include <stdio.h>
#include <string.h>
#include <ctype.h>

void whisper_to_the_moon(char *str) {
    printf("\nThe moon whispers secrets as I unravel the cosmic thread of characters...\n");
    int len = strlen(str);
    char reversed[len + 1]; // +1 for the null terminator
    int j = 0;

    for (int i = len - 1; i >= 0; i--) {
        if (isalpha(str[i])) { // Only consider alphabetic characters
            reversed[j++] = tolower(str[i]); // Convert to lowercase
        }
    }
    reversed[j] = '\0'; // End reversed string with null terminator
    
    printf("Reversed whispers echo in the void: '%s'\n", reversed);
    
    // The surreal dance of characters
    if (strcmp(reversed, str) == 0) {
        printf("A palindrome emerges from the depths of existence: '%s'\n", str);
    } else {
        printf("The winds of fate have spoken: '%s' is not a palindrome...\n", str);
    }
}

void collect_distorted_reflections(char str[]) {
    printf("\nA collection of distorted reflections...\n");
    char temp[100];
    int i = 0;

    while (str[i]) {
        // Extracting characters from a different universe
        if (isalpha(str[i])) {
            temp[strlen(temp)] = str[i];
        }
        i++;
    }
    
    temp[i] = '\0'; // Finalize temp string
    printf("Gathered reflections: '%s'. Let's converse with the palindrome spirits.\n", temp);

    whisper_to_the_moon(temp);
}

int main() {
    char phrase[100];
    
    printf("Enter a phrase to unveil the palindrome mystery: ");
    fgets(phrase, sizeof(phrase), stdin);
    
    // Strip newline character
    phrase[strcspn(phrase, "\n")] = 0;

    printf("\nThe strange journey begins with the input: '%s'\n", phrase);
    
    collect_distorted_reflections(phrase);
    
    printf("\nThe game of palindromes continues, like shadows dancing at dusk...\n");
    return 0;
}