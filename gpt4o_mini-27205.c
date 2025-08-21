//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 256

void toLower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

void printFrequency(const char *str) {
    int frequency[26] = {0};
    
    for (int i = 0; str[i]; i++) {
        if (isalpha(str[i])) {
            frequency[tolower(str[i]) - 'a']++;
        }
    }

    printf("Character Frequency:\n");
    for (int i = 0; i < 26; i++) {
        if (frequency[i] > 0) {
            printf("%c: %d\n", 'a' + i, frequency[i]);
        }
    }
}

int areAnagrams(const char *str1, const char *str2) {
    int count[26] = {0};
    
    while (*str1) {
        if (isalpha(*str1)) {
            count[tolower(*str1) - 'a']++;
        }
        str1++;
    }
    
    while (*str2) {
        if (isalpha(*str2)) {
            count[tolower(*str2) - 'a']--;
        }
        str2++;
    }
    
    for (int i = 0; i < 26; i++) {
        if (count[i] != 0) return 0;
    }
    return 1;
}

void findClue(const char *mystery) {
    char clue[MAX_LEN];
    printf("Enter your clue to compare: ");
    fgets(clue, MAX_LEN, stdin);
    clue[strcspn(clue, "\n")] = 0;  // Remove trailing newline
    
    toLower(clue);
    toLower(mystery);

    if (areAnagrams(mystery, clue)) {
        printf("Aha! The clue is an anagram of the mystery!\n");
    } else {
        printf("Alas! The clue does not match the mystery.\n");
    }
}

void analyzeMystery(char *mystery) {
    printf("Analyzing the mystery: \"%s\"\n", mystery);
    toLower(mystery);
    printFrequency(mystery); 
    findClue(mystery);
}

int main() {
    char mystery[MAX_LEN];
    
    printf("Welcome to the Sherlock Holmes String Manipulation!\n");
    printf("Please enter the mystery string: ");
    fgets(mystery, MAX_LEN, stdin);
    mystery[strcspn(mystery, "\n")] = 0; // Remove trailing newline

    analyzeMystery(mystery);

    printf("\nIf you want to unravel another mystery, just run the program again.\n");
    return 0;
}