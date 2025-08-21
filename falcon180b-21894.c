//Falcon-180B DATASET v1.0 Category: File handling ; Style: multivariable
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define MAX_SIZE 1000000

char input_string[MAX_SIZE];
int input_length;

void remove_whitespaces(char* str) {
    int i = 0;
    int j = 0;

    while (str[i]) {
        if (!isspace(str[i])) {
            str[j++] = tolower(str[i]);
        }
        i++;
    }
    str[j] = '\0';
}

void count_words_sentences_paragraphs(char* str) {
    int word_count = 0;
    int sentence_count = 0;
    int paragraph_count = 0;

    char* token = strtok(str, ".?!");

    while (token!= NULL) {
        if (token[0] == '\0') {
            paragraph_count++;
        }
        else if (token[strlen(token) - 1] == '.') {
            sentence_count++;
        }
        else if (token[strlen(token) - 1] == '?' || token[strlen(token) - 1] == '!') {
            sentence_count++;
        }
        else {
            word_count++;
        }

        token = strtok(NULL, ".?!");
    }

    printf("Word count: %d\n", word_count);
    printf("Sentence count: %d\n", sentence_count);
    printf("Paragraph count: %d\n", paragraph_count);
}

int main() {
    FILE* file_ptr;
    char ch;

    file_ptr = fopen("example.txt", "r");

    if (file_ptr == NULL) {
        printf("Cannot open file.\n");
        exit(1);
    }

    input_length = 0;

    while ((ch = fgetc(file_ptr))!= EOF) {
        input_string[input_length++] = ch;
    }

    input_string[input_length] = '\0';

    remove_whitespaces(input_string);

    count_words_sentences_paragraphs(input_string);

    fclose(file_ptr);

    return 0;
}