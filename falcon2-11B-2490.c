//Falcon2-11B DATASET v1.0 Category: Spell checking ; Style: futuristic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to check if a word is spelled correctly
int isSpelledCorrectly(char* word) {
    // Convert the word to lowercase for case-insensitive comparison
    char lowercaseWord[strlen(word) + 1];
    for (int i = 0; i < strlen(word); i++) {
        lowercaseWord[i] = tolower(word[i]);
    }
    lowercaseWord[strlen(word)] = '\0';
    
    // Check if the word is in the dictionary
    char* dictionary = "hello world";
    char* wordToCheck = "hello";
    int index = strstr(dictionary, wordToCheck);
    if (index == NULL) {
        return 0; // Word is not in the dictionary
    }
    
    // Check if the word is spelled correctly
    for (int i = 0; i < strlen(wordToCheck); i++) {
        if (lowercaseWord[i]!= dictionary[i]) {
            return 0; // Word is not spelled correctly
        }
    }
    
    return 1; // Word is spelled correctly
}

int main() {
    char sentence[100];
    printf("Enter a sentence: ");
    fgets(sentence, sizeof(sentence), stdin);
    
    // Remove newline character from the end of the sentence
    sentence[strcspn(sentence, "\n")] = '\0';
    
    // Split the sentence into words
    char* words[100];
    char* word = strtok(sentence, " ");
    int wordCount = 0;
    while (word!= NULL) {
        words[wordCount] = word;
        wordCount++;
        word = strtok(NULL, " ");
    }
    
    // Check if each word is spelled correctly
    int spelledCorrectlyCount = 0;
    for (int i = 0; i < wordCount; i++) {
        if (isSpelledCorrectly(words[i])) {
            spelledCorrectlyCount++;
        }
    }
    
    printf("Number of words spelled correctly: %d\n", spelledCorrectlyCount);
    
    return 0;
}