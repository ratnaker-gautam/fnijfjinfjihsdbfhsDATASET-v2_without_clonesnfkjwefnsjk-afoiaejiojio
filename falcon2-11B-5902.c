//Falcon2-11B DATASET v1.0 Category: Spell checking ; Style: multiplayer
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

void check_spelling(char* sentence) {
    char* word = strtok(sentence, " ");
    while (word!= NULL) {
        int length = strlen(word);
        char* cleaned_word = (char*) malloc(length + 1);
        for (int i = 0; i < length; i++) {
            cleaned_word[i] = tolower(word[i]);
        }
        cleaned_word[length] = '\0';

        char* correct_word = (char*) malloc(length + 1);
        strcpy(correct_word, cleaned_word);
        strcpy(correct_word, " ");

        char* dictionary = (char*) malloc(length + 1);
        strcpy(dictionary, cleaned_word);
        strcpy(dictionary, " ");

        int index = 0;
        while (index < length) {
            char* temp = (char*) malloc(length + 1);
            strcpy(temp, cleaned_word);
            strcpy(temp, " ");
            if (strstr(correct_word, cleaned_word)!= NULL) {
                strcat(temp, " ");
                strcat(temp, cleaned_word);
                strcat(temp, " ");
            }
            strcat(dictionary, temp);
            index++;
        }

        if (strstr(correct_word, cleaned_word)!= NULL) {
            printf("%s is spelled correctly.\n", cleaned_word);
        } else {
            printf("%s is spelled incorrectly.\n", cleaned_word);
        }

        free(cleaned_word);
        free(correct_word);
        free(dictionary);
        word = strtok(NULL, " ");
    }
}

int main() {
    char* sentence = "This is a sample sentence with spelling errors.";
    check_spelling(sentence);
    return 0;
}