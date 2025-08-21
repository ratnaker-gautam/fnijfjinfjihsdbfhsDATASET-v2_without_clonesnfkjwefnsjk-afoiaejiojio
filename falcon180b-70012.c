//Falcon-180B DATASET v1.0 Category: Data mining ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_word_counts(const void* a, const void* b) {
    struct word_count* wc1 = (struct word_count*) a;
    struct word_count* wc2 = (struct word_count*) b;
    return strcmp(wc1->word, wc2->word);
}

int main() {
    char input_text[1000000]; // Buffer to store input text
    char word[MAX_WORD_LENGTH]; // Buffer to store each word
    struct word_count word_counts[MAX_WORDS]; // Array to store word counts
    int num_words = 0; // Number of unique words found

    printf("Enter input text: ");
    fgets(input_text, sizeof(input_text), stdin); // Read input text from user

    // Remove leading/trailing whitespace from input text
    input_text[strcspn(input_text, "\n")] = '\0';

    // Tokenize input text into words
    char* token = strtok(input_text, ",.?!;:");
    while (token!= NULL) {
        strcpy(word, token);
        token = strtok(NULL, ",.?!;:");
        if (num_words >= MAX_WORDS) {
            printf("Maximum number of unique words (%d) reached.\n", MAX_WORDS);
            break;
        }
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(word_counts[i].word, word) == 0) {
                // Word already exists in array, increment its count
                word_counts[i].count++;
                break;
            }
        }
        if (i == num_words) {
            // Word does not exist in array, add it and increment num_words
            strcpy(word_counts[num_words].word, word);
            word_counts[num_words].count = 1;
            num_words++;
        }
    }

    // Sort word_counts array by word in ascending order
    qsort(word_counts, num_words, sizeof(struct word_count), compare_word_counts);

    // Print word counts
    printf("Word\tCount\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t%d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}