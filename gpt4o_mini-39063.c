//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: minimalist
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define CAT_LANGUAGE_VOCAB_SIZE 10

void translate_to_cat(char *line);
void to_lower(char *str);
void replace_word(char *line, const char *word, const char *replacement);

const char *cat_language_vocab[CAT_LANGUAGE_VOCAB_SIZE][2] = {
    {"hello", "meow"},
    {"friend", "purr"},
    {"love", "furry"},
    {"food", "noms"},
    {"play", "bat"},
    {"sleep", "nap"},
    {"home", "paws"},
    {"dog", "enemy"},
    {"cat", "royalty"},
    {"happy", "frolic"},
};

int main() {
    char line[MAX_LINE_LENGTH];

    printf("Enter your phrase (type 'exit' to quit):\n");
    
    while (1) {
        printf("> ");
        if (fgets(line, sizeof(line), stdin) == NULL) {
            break; // EOF or error
        }
        
        // Remove newline character
        line[strcspn(line, "\n")] = 0;

        if (strcmp(line, "exit") == 0) {
            break;
        }

        translate_to_cat(line);
        printf("Translated: %s\n", line);
    }
    
    return 0;
}

void translate_to_cat(char *line) {
    for (int i = 0; i < CAT_LANGUAGE_VOCAB_SIZE; i++) {
        replace_word(line, cat_language_vocab[i][0], cat_language_vocab[i][1]);
    }
}

void replace_word(char *line, const char *word, const char *replacement) {
    char buffer[MAX_LINE_LENGTH];
    char *pos;
    int index = 0;
    int word_length = strlen(word);
    int replacement_length = strlen(replacement);

    while ((pos = strstr(line, word)) != NULL) {
        // Copy characters from original string to buffer
        strncpy(buffer + index, line, pos - line);
        index += pos - line;
        // Copy replacement word to buffer
        strcpy(buffer + index, replacement);
        index += replacement_length;
        // Move past the word that was replaced
        line = pos + word_length;
    }
    // Copy remaining part of the string
    strcpy(buffer + index, line);
    strcpy(line, buffer);
}

void to_lower(char *str) {
    while(*str) {
        *str = tolower(*str);
        str++;
    }
}