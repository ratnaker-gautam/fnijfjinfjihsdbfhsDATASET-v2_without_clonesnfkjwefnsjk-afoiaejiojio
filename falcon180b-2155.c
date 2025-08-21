//Falcon-180B DATASET v1.0 Category: Text processing ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 50
#define MAX_SENTENCE_LENGTH 100
#define MAX_PARAGRAPH_LENGTH 500

// Function prototypes
void remove_punctuations(char *str);
int is_word(char *str);
int is_sentence(char *str);
int is_paragraph(char *str);

int main() {
    char input[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    char sentence[MAX_SENTENCE_LENGTH];
    char paragraph[MAX_PARAGRAPH_LENGTH];

    printf("Enter some text:\n");
    fgets(input, MAX_LINE_LENGTH, stdin);

    remove_punctuations(input);

    printf("Words:\n");
    char *token = strtok(input, " ");
    while (token!= NULL) {
        strcpy(word, token);
        remove_punctuations(word);
        printf("%s\n", word);
        token = strtok(NULL, " ");
    }

    printf("\nSentences:\n");
    token = strtok(input, ".");
    while (token!= NULL) {
        strcpy(sentence, token);
        remove_punctuations(sentence);
        printf("%s\n", sentence);
        token = strtok(NULL, ".");
    }

    printf("\nParagraphs:\n");
    token = strtok(input, ".");
    while (token!= NULL) {
        strcat(paragraph, token);
        token = strtok(NULL, ".");
    }
    remove_punctuations(paragraph);
    printf("%s\n", paragraph);

    return 0;
}

void remove_punctuations(char *str) {
    int i = 0;
    while (str[i]!= '\0') {
        if (!isalnum(str[i])) {
            strcpy(&str[i], &str[i+1]);
        } else {
            i++;
        }
    }
}

int is_word(char *str) {
    int i = 0;
    while (str[i]!= '\0') {
        if (!isalnum(str[i])) {
            return 0;
        }
        i++;
    }
    return 1;
}

int is_sentence(char *str) {
    int i = 0;
    while (str[i]!= '\0') {
        if (!isalnum(str[i])) {
            if (str[i] == '.' || str[i] == '!' || str[i] == '?') {
                return 1;
            }
        }
        i++;
    }
    return 0;
}

int is_paragraph(char *str) {
    int i = 0;
    while (str[i]!= '\0') {
        if (!isalnum(str[i])) {
            if (str[i] == '.' || str[i] == '!' || str[i] == '?') {
                return 0;
            }
        }
        i++;
    }
    return 1;
}