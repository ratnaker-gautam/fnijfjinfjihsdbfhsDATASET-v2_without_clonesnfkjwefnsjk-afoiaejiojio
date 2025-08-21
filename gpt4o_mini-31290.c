//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

void countCharacters(const char *text, int *vowelCount, int *consonantCount) {
    *vowelCount = 0;
    *consonantCount = 0;

    for (int i = 0; i < strlen(text); i++) {
        char ch = tolower(text[i]);
        if (isalpha(ch)) {
            if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u') {
                (*vowelCount)++;
            } else {
                (*consonantCount)++;
            }
        }
    }
}

void printCheerfulMessage(int vowels, int consonants) {
    printf("\nYay! You've got:\n");
    printf("- %d lovely vowels! 🎤\n", vowels);
    printf("- %d cool consonants! 🎸\n", consonants);
    
    if (vowels > consonants) {
        printf("Wow! Your text is very melodic! 🎶\n");
    } else if (consonants > vowels) {
        printf("Strong and sturdy! Your text has a solid structure! 💪\n");
    } else {
        printf("Balanced harmony! You have created a wonderful blend! ⚖️\n");
    }

    printf("Keep up the great work! 🌟\n");
}

int main() {
    char text[MAX_LENGTH];

    printf("🎉 Welcome to the Cheerful Text Processor! 🎉\n");
    printf("Please enter your text (max %d characters):\n", MAX_LENGTH - 1);
    
    fgets(text, MAX_LENGTH, stdin);
    
    // Remove the trailing newline character, if present
    text[strcspn(text, "\n")] = 0;

    int vowelCount, consonantCount;
    countCharacters(text, &vowelCount, &consonantCount);
    
    printCheerfulMessage(vowelCount, consonantCount);
    
    printf("Thank you for using this program! Remember, every letter counts! 🥳\n");
    return 0;
}