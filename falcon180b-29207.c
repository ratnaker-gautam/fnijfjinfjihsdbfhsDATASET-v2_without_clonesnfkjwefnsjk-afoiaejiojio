//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_words(const void *a, const void *b) {
    struct word_count *word1 = (struct word_count *)a;
    struct word_count *word2 = (struct word_count *)b;

    return strcmp(word1->word, word2->word);
}

void process_email(char *email) {
    int word_count = 0;
    struct word_count words[1000];
    char word[MAX_WORD_LENGTH];
    char *token;

    // Tokenize the email into words
    token = strtok(email, " \t\r\n\f\v\a\b");
    while (token!= NULL) {
        if (word_count >= 1000) {
            printf("Error: Too many words in email.\n");
            exit(1);
        }

        strcpy(word, token);
        convert_to_lower(word);
        strcpy(words[word_count].word, word);
        words[word_count].count = 1;
        word_count++;

        token = strtok(NULL, " \t\r\n\f\v\a\b");
    }

    // Sort the words alphabetically
    qsort(words, word_count, sizeof(struct word_count), compare_words);

    // Print the word count for each word
    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

void convert_to_lower(char *word) {
    int length = strlen(word);
    for (int i = 0; i < length; i++) {
        if (isalpha(word[i])) {
            word[i] = tolower(word[i]);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <email_file>\n", argv[0]);
        exit(1);
    }

    FILE *file;
    char email[10000];
    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error: Could not open email file.\n");
        exit(1);
    }

    while (fgets(email, 10000, file)!= NULL) {
        process_email(email);
    }

    fclose(file);
    return 0;
}