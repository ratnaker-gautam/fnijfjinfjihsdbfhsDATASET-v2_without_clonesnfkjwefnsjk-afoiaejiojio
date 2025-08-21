//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

void reverseString(char *str);
void toUpperCase(char *str);
int countVowels(const char *str);
void curiousNarrative(const char *original, char *reversed, char *upper, int vowelCount);

int main() {
    char input[MAX_LENGTH];
    
    printf("Welcome to the Curious String Manipulator!\n");
    printf("Please enter a string (max %d characters): ", MAX_LENGTH - 1);
    fgets(input, MAX_LENGTH, stdin);
    
    // Remove the newline character from fgets
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    char reversed[MAX_LENGTH];
    char upper[MAX_LENGTH];
    
    // Perform string manipulations
    strcpy(reversed, input);
    reverseString(reversed);
    
    strcpy(upper, input);
    toUpperCase(upper);
    
    int vowelCount = countVowels(input);
    
    // Present the curious narrative
    curiousNarrative(input, reversed, upper, vowelCount);

    return 0;
}

void reverseString(char *str) {
    int n = strlen(str);
    for (int i = 0; i < n / 2; i++) {
        char temp = str[i];
        str[i] = str[n - i - 1];
        str[n - i - 1] = temp;
    }
}

void toUpperCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

int countVowels(const char *str) {
    int count = 0;
    for (int i = 0; str[i]; i++) {
        char ch = tolower(str[i]);
        if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u') {
            count++;
        }
    }
    return count;
}

void curiousNarrative(const char *original, char *reversed, char *upper, int vowelCount) {
    printf("\n🎩 A Curious Journey has Begun! 🎩\n");
    printf("Your original string: \"%s\"\n", original);
    printf("As we peeked behind the curtain, we found something remarkable...\n");
    
    printf("🔄 Reversed string: \"%s\"\n", reversed);
    printf("Such elegance in reversal! It feels like a riddle from long ago...\n");
    
    printf("🔠 Uppercase Transformation: \"%s\"\n", upper);
    printf("And lo! The words have been awakened in their majestic form!\n");
    
    printf("📊 Vowel Count: There are %d delightful vowels living in your string!\n", vowelCount);
    printf("Each vowel holds a secret that dances on the tip of your tongue...\n");
    
    printf("🎉 Thank you for embarking on this curious adventure with your string! 🎉\n");
}