//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: unmistakable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function to reverse a string
void reverseString(char *str) {
    int n = strlen(str);
    for (int i = 0; i < n / 2; i++) {
        char temp = str[i];
        str[i] = str[n - i - 1];
        str[n - i - 1] = temp;
    }
}

// Function to change the case of each character
void changeCase(char *str) {
    for (int i = 0; str[i]; i++) {
        if (islower(str[i])) {
            str[i] = toupper(str[i]);
        } else if (isupper(str[i])) {
            str[i] = tolower(str[i]);
        }
    }
}

// Function to count vowels and consonants
void countVowelsAndConsonants(char *str, int *vowels, int *consonants) {
    *vowels = 0;
    *consonants = 0;
    for (int i = 0; str[i]; i++) {
        char ch = tolower(str[i]);
        if (isalpha(ch)) {
            if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u') {
                (*vowels)++;
            } else {
                (*consonants)++;
            }
        }
    }
}

// Main function to interact with the user
int main() {
    char str[MAX_LENGTH];
    int vowels, consonants;

    printf("Welcome to the String Manipulation Program!\n");
    printf("Please enter a string (max %d characters):\n", MAX_LENGTH - 1);
    fgets(str, MAX_LENGTH, stdin);
    str[strcspn(str, "\n")] = 0; // Remove newline character from input

    // Output original string
    printf("\nOriginal String: \"%s\"\n", str);

    // Reverse the string
    char reversed[MAX_LENGTH];
    strcpy(reversed, str);
    reverseString(reversed);
    printf("Reversed String: \"%s\"\n", reversed);
    
    // Change the case of the string
    char caseChanged[MAX_LENGTH];
    strcpy(caseChanged, str);
    changeCase(caseChanged);
    printf("Case Changed String: \"%s\"\n", caseChanged);

    // Count vowels and consonants
    countVowelsAndConsonants(str, &vowels, &consonants);
    printf("Total Vowels: %d\n", vowels);
    printf("Total Consonants: %d\n", consonants);
    
    // Print additional information
    printf("\nFun Fact:\n");
    printf("If you combine the reversed string \"%s\" with the case changed string \"%s\", you create a unique new string!\n",
           reversed, caseChanged);
    printf("Here's an abstract of that combination: \"%s\"\n", strcat(reversed, caseChanged));

    printf("\nThank you for using the String Manipulation Program!\n");
    return 0;
}