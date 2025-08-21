//Falcon-180B DATASET v1.0 Category: Text processing ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 20

struct word {
    char *word;
    int count;
};

int compare_words(const void *a, const void *b) {
    struct word *w1 = (struct word *)a;
    struct word *w2 = (struct word *)b;
    return strcmp(w1->word, w2->word);
}

int main() {
    char input_text[10000];
    char *word;
    int word_len;
    struct word words[MAX_WORDS];
    int num_words = 0;
    int i;

    printf("Enter the input text: ");
    fgets(input_text, sizeof(input_text), stdin);

    // Remove newline character
    input_text[strcspn(input_text, "\n")] = '\0';

    // Convert to lowercase
    for (i = 0; input_text[i]!= '\0'; i++) {
        input_text[i] = tolower(input_text[i]);
    }

    // Tokenize the input text
    word = strtok(input_text, ",.?!;:");
    while (word!= NULL) {
        word_len = strlen(word);
        if (num_words >= MAX_WORDS) {
            printf("Error: Too many words.\n");
            exit(1);
        }
        words[num_words].word = malloc(word_len + 1);
        strcpy(words[num_words].word, word);
        words[num_words].count = 1;
        num_words++;
        word = strtok(NULL, ",.?!;:");
    }

    // Sort the words alphabetically
    qsort(words, num_words, sizeof(struct word), compare_words);

    // Print the word count
    printf("Word count:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}