//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_SUMMARY_LENGTH 200
#define MAX_SENTENCES 50
#define MAX_WORDS 100
#define DELIMITER "."

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

void extract_sentences(char *text, char sentences[MAX_SENTENCES][MAX_TEXT_LENGTH], int *sentence_count) {
    char *token = strtok(text, DELIMITER);
    while (token != NULL && *sentence_count < MAX_SENTENCES) {
        strcpy(sentences[*sentence_count], token);
        (*sentence_count)++;
        token = strtok(NULL, DELIMITER);
    }
}

int word_count(char *sentence) {
    int count = 0;
    char *token = strtok(sentence, " \n");
    while (token != NULL) {
        count++;
        token = strtok(NULL, " \n");
    }
    return count;
}

void summarize_text(char sentences[MAX_SENTENCES][MAX_TEXT_LENGTH], int sentence_count) {
    int summary_index = 0;
    char summary[MAX_SUMMARY_LENGTH] = "";

    for (int i = 0; i < sentence_count; i++) {
        char temp_sentence[MAX_TEXT_LENGTH];
        strcpy(temp_sentence, sentences[i]);
        
        int count = word_count(temp_sentence);
        
        if (count >= 5 && summary_index + strlen(temp_sentence) + 1 < MAX_SUMMARY_LENGTH) {
            if (summary_index > 0) {
                strcat(summary, ". ");
            }
            strcat(summary, temp_sentence);
            summary_index += strlen(temp_sentence) + 2;
        }
    }

    printf("Summary:\n%s\n", summary);
}

int main() {
    char text[MAX_TEXT_LENGTH];
    char sentences[MAX_SENTENCES][MAX_TEXT_LENGTH];
    int sentence_count = 0;

    printf("Enter the text to be summarized (end with \"END\"):\n");

    while (fgets(text, sizeof(text), stdin)) {
        if (strstr(text, "END") != NULL) {
            *strstr(text, "END") = '\0'; // Replace "END" with NULL terminator
            break;
        }
        strcat(text, text);
    }

    to_lowercase(text);
    
    extract_sentences(text, sentences, &sentence_count);
    summarize_text(sentences, sentence_count);

    return 0;
}