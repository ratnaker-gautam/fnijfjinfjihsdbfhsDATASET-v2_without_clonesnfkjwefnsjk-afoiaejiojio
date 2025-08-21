//Falcon-180B DATASET v1.0 Category: Text processing ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_words(const void *a, const void *b) {
    struct word_count *word1 = (struct word_count *)a;
    struct word_count *word2 = (struct word_count *)b;

    return strcmp(word1->word, word2->word);
}

void process_text(char *text) {
    int i, j, k, word_length;
    char word[MAX_WORD_LENGTH];
    char *token;
    struct word_count words[MAX_WORDS];
    int num_words = 0;

    // Convert text to lowercase
    for (i = 0; text[i]!= '\0'; i++) {
        text[i] = tolower(text[i]);
    }

    // Tokenize text into words
    token = strtok(text, ",.?!;:\"'()[]{}<>");
    while (token!= NULL) {
        word_length = strlen(token);
        if (word_length <= MAX_WORD_LENGTH) {
            strcpy(word, token);
            for (j = 0; j < num_words; j++) {
                if (strcmp(word, words[j].word) == 0) {
                    words[j].count++;
                    break;
                }
            }
            if (j == num_words) {
                strcpy(words[num_words].word, word);
                words[num_words].count = 1;
                num_words++;
            }
        }
        token = strtok(NULL, ",.?!;:\"'()[]{}<>");
    }

    // Sort words alphabetically
    qsort(words, num_words, sizeof(struct word_count), compare_words);

    // Print word count
    printf("Word Count:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    char text[1000000];
    printf("Enter the text to process: ");
    fgets(text, sizeof(text), stdin);
    process_text(text);
    return 0;
}