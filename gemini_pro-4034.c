//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// This function counts the number of words in a string.
int word_count(char *s) {
    int count = 0;
    int in_word = 0;

    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] == ' ' || s[i] == '\t' || s[i] == '\n') {
            in_word = 0;
        } else if (!in_word) {
            in_word = 1;
            count++;
        }
    }

    return count;
}

// This function prints a histogram of the word lengths in a string.
void word_length_histogram(char *s) {
    int lengths[100] = {0};
    int max_length = 0;

    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] == ' ' || s[i] == '\t' || s[i] == '\n') {
            lengths[max_length]++;
            max_length = 0;
        } else {
            max_length++;
        }
    }

    for (int i = 0; i <= max_length; i++) {
        printf("%d: %d\n", i, lengths[i]);
    }
}

// This function prints a list of the most common words in a string.
void most_common_words(char *s) {
    char *words[1000];
    int counts[1000];

    int num_words = 0;
    int max_count = 0;

    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] == ' ' || s[i] == '\t' || s[i] == '\n') {
            words[num_words] = malloc(max_count + 1);
            strcpy(words[num_words], s + i - max_count);
            counts[num_words] = max_count;
            num_words++;
            max_count = 0;
        } else {
            max_count++;
        }
    }

    for (int i = 0; i < num_words; i++) {
        for (int j = i + 1; j < num_words; j++) {
            if (counts[i] < counts[j]) {
                int temp = counts[i];
                counts[i] = counts[j];
                counts[j] = temp;

                char *temp2 = words[i];
                words[i] = words[j];
                words[j] = temp2;
            }
        }
    }

    for (int i = 0; i < 10; i++) {
        printf("%s: %d\n", words[i], counts[i]);
    }
}

int main() {
    char *s = "This is a test string with some words in it.";

    printf("Word count: %d\n", word_count(s));
    word_length_histogram(s);
    most_common_words(s);

    return 0;
}