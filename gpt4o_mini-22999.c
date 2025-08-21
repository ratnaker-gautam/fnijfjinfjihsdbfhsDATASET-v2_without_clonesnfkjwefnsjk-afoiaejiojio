//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: light-weight
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

void reverseString(char str[]) {
    int n = strlen(str);
    for (int i = 0; i < n / 2; i++) {
        char temp = str[i];
        str[i] = str[n - i - 1];
        str[n - i - 1] = temp;
    }
}

int countVowels(char str[]) {
    int count = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        char ch = tolower(str[i]);
        if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u') {
            count++;
        }
    }
    return count;
}

void toPigLatin(char str[], char result[]) {
    int len = strlen(str);
    if (len == 0) {
        strcpy(result, "");
        return;
    }

    char firstChar = str[0];
    if (isalpha(firstChar)) {
        strcpy(result, str + 1);
        strncat(result, "ay", 2);
        strncat(result, " ", 1);
        strncat(result, &firstChar, 1);
    } else {
        strcpy(result, str);
    }
}

int main() {
    char input[MAX_LENGTH];
    char pigLatinOutput[MAX_LENGTH];
    
    printf("Welcome to the String Manipulation Program!\n");
    
    printf("Please enter a string (max %d characters): ", MAX_LENGTH - 1);
    fgets(input, MAX_LENGTH, stdin);
    
    // Remove newline character from fgets
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }
    
    printf("You entered: %s\n", input);
    
    // Reverse String
    char reversed[MAX_LENGTH];
    strcpy(reversed, input);
    reverseString(reversed);
    printf("Reversed String: %s\n", reversed);
    
    // Count Vowels
    int vowelCount = countVowels(input);
    printf("Number of vowels in the string: %d\n", vowelCount);
    
    // Convert to Pig Latin
    toPigLatin(input, pigLatinOutput);
    printf("String in Pig Latin: %s\n", pigLatinOutput);
    
    printf("Do you want to perform more operations on this string? (y/n): ");
    char choice[3];
    fgets(choice, sizeof(choice), stdin);
    
    while (choice[0] == 'y' || choice[0] == 'Y') {
        printf("Please enter a new string: ");
        fgets(input, MAX_LENGTH, stdin);
        
        // Remove newline character from fgets
        len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }
        
        printf("You entered: %s\n", input);
    
        // Reverse String again
        strcpy(reversed, input);
        reverseString(reversed);
        printf("Reversed String: %s\n", reversed);
        
        // Count Vowels again
        vowelCount = countVowels(input);
        printf("Number of vowels in the string: %d\n", vowelCount);
        
        // Convert to Pig Latin again
        toPigLatin(input, pigLatinOutput);
        printf("String in Pig Latin: %s\n", pigLatinOutput);
        
        printf("Do you want to perform more operations on this string? (y/n): ");
        fgets(choice, sizeof(choice), stdin);
    }
    
    printf("Thank you for using the String Manipulation Program!\n");
    return 0;
}