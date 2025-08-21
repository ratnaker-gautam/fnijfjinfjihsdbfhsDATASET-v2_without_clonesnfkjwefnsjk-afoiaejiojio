//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to count the number of words in a string
int word_count(char *str) {
    int count = 0;
    int i = 0;
    int in_word = 0;

    while (str[i] != '\0') {
        if (str[i] == ' ' || str[i] == '\n' || str[i] == '\t') {
            in_word = 0;
        } else if (!in_word) {
            count++;
            in_word = 1;
        }

        i++;
    }

    return count;
}

// Function to print the histogram of the word lengths in a string
void word_length_histogram(char *str) {
    int histogram[100] = {0};
    int i = 0;
    int word_length = 0;

    while (str[i] != '\0') {
        if (str[i] == ' ' || str[i] == '\n' || str[i] == '\t') {
            histogram[word_length]++;
            word_length = 0;
        } else {
            word_length++;
        }

        i++;
    }

    histogram[word_length]++;

    for (i = 0; i < 100; i++) {
        if (histogram[i] > 0) {
            printf("%d: %d\n", i, histogram[i]);
        }
    }
}

// Function to print the longest word in a string
void longest_word(char *str) {
    int max_length = 0;
    int current_length = 0;
    int i = 0;
    int start_index = 0;
    int end_index = 0;

    while (str[i] != '\0') {
        if (str[i] == ' ' || str[i] == '\n' || str[i] == '\t') {
            if (current_length > max_length) {
                max_length = current_length;
                end_index = i - 1;
            }

            current_length = 0;
        } else {
            current_length++;
        }

        i++;
    }

    if (current_length > max_length) {
        max_length = current_length;
        end_index = i - 1;
    }

    start_index = end_index - max_length + 1;

    for (i = start_index; i <= end_index; i++) {
        printf("%c", str[i]);
    }

    printf("\n");
}

// Function to print the most frequent word in a string
void most_frequent_word(char *str) {
    char *words[100];
    int word_counts[100];
    int num_words = 0;
    int i = 0;
    int j = 0;
    int max_count = 0;
    int most_frequent_index = -1;

    while (str[i] != '\0') {
        if (str[i] == ' ' || str[i] == '\n' || str[i] == '\t') {
            words[num_words] = malloc(i - j + 1);
            strncpy(words[num_words], &str[j], i - j);
            words[num_words][i - j] = '\0';
            word_counts[num_words] = 1;
            num_words++;

            j = i + 1;
        }

        i++;
    }

    words[num_words] = malloc(i - j + 1);
    strncpy(words[num_words], &str[j], i - j);
    words[num_words][i - j] = '\0';
    word_counts[num_words] = 1;
    num_words++;

    for (i = 0; i < num_words; i++) {
        for (j = i + 1; j < num_words; j++) {
            if (strcmp(words[i], words[j]) == 0) {
                word_counts[i]++;
                word_counts[j] = -1;
            }
        }
    }

    for (i = 0; i < num_words; i++) {
        if (word_counts[i] > max_count) {
            max_count = word_counts[i];
            most_frequent_index = i;
        }
    }

    if (most_frequent_index != -1) {
        printf("%s: %d\n", words[most_frequent_index], max_count);
    } else {
        printf("No most frequent word found.\n");
    }

    for (i = 0; i < num_words; i++) {
        free(words[i]);
    }
}

int main() {
    char *str = "This is a string with many words of different lengths.";

    printf("Word count: %d\n", word_count(str));
    printf("Word length histogram:\n");
    word_length_histogram(str);
    printf("Longest word: "); longest_word(str);
    printf("Most frequent word: "); most_frequent_word(str);

    return 0;
}