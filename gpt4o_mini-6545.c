//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORDS 100

void to_lower_case(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int word_frequency(const char *text, const char *word) {
    int count = 0;
    char *text_copy = strdup(text);
    char *token = strtok(text_copy, " ,.!?;:\n\r");

    to_lower_case((char *)word);
    
    while (token != NULL) {
        char temp[MAX_WORD_LENGTH];
        strcpy(temp, token);
        to_lower_case(temp);
        
        if (strcmp(temp, word) == 0) {
            count++;
        }
        token = strtok(NULL, " ,.!?;:\n\r");
    }
    free(text_copy);
    return count;
}

void alert_result(const char *word, int frequency) {
    printf("The word '%s' appears %d times on this page.\n", word, frequency);
}

int main() {
    char *page_content = "This is a sample web page content. This page is designed to show how the word frequency can be calculated. The word 'this' appears multiple times in this content.";
    char word_to_find[MAX_WORD_LENGTH];

    printf("Enter the word to search for: ");
    scanf("%49s", word_to_find);
    
    int frequency = word_frequency(page_content, word_to_find);
    
    alert_result(word_to_find, frequency);
    
    return 0;
}