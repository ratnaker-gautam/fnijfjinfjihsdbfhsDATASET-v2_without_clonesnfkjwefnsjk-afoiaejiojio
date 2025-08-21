//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: peaceful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT 100
#define MAX_WORDS 20

// Fun function to convert a word into Cat Language
void translateToCatLanguage(const char *word, char *translatedWord) {
    int len = strlen(word);
    
    // Start with a happy "Meow"
    strcpy(translatedWord, "Meow-");
    
    // Append the original word in a playful way
    for (int i = 0; i < len; i++) {
        translatedWord[strlen(translatedWord)] = tolower(word[i]);
    }
    
    // Add an ending purr
    strcat(translatedWord, "-Purr");
}

// Function to split input into words and translate
void translateSentence(const char *sentence, char translatedSentences[MAX_WORDS][MAX_INPUT]) {
    char buffer[MAX_INPUT];
    strcpy(buffer, sentence);
    
    char *token = strtok(buffer, " ");
    int index = 0;

    while (token != NULL && index < MAX_WORDS) {
        char translatedWord[MAX_INPUT];
        translateToCatLanguage(token, translatedWord);
        strcpy(translatedSentences[index], translatedWord);
        
        token = strtok(NULL, " ");
        index++;
    }
}

// Main function to interact with the user in a peaceful manner
int main() {
    char input[MAX_INPUT];
    char translatedSentences[MAX_WORDS][MAX_INPUT];

    // Greet the user warmly
    printf("Hello, dear friend! Welcome to the Cat Language Translator.\n");
    printf("Please enter a sentence in English (max %d characters):\n", MAX_INPUT - 1);
    
    // Taking input from user
    fgets(input, MAX_INPUT, stdin);
    input[strcspn(input, "\n")] = 0;  // Remove newline character from input

    // Translate the sentence into Cat Language
    translateSentence(input, translatedSentences);
    
    // Output the translation
    printf("\nIn Cat Language, your sentence would be:\n");
    for (int i = 0; translatedSentences[i][0] != '\0'; i++) {
        printf("%s ", translatedSentences[i]);
    }
    
    // Ending with a gentle farewell
    printf("\n\nThank you for visiting! May your days be filled with joy and purring cats.\n");
    return 0;
}