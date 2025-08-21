//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: peaceful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to calculate the frequency of a word in a text
int calculate_frequency(char *word, char *text) {
    int frequency = 0;
    char *ptr = strstr(text, word);

    while (ptr != NULL) {
        frequency++;
        ptr = strstr(ptr + 1, word);
    }

    return frequency;
}

// Function to print the top 5 most frequent words
void print_top_5(char *text, char **words) {
    int i, j, max_frequency = 0;

    for (i = 0; i < 5; i++) {
        max_frequency = 0;

        for (j = 0; j < strlen(words[i]); j++) {
            if (words[i][j] == 'a' || words[i][j] == 'e' || words[i][j] == 'i' ||
                    words[i][j] == 'o' || words[i][j] == 'u') {
                max_frequency++;
            }
        }

        if (max_frequency > words[i][0] - 'a') {
            printf("%d. %s\n", i + 1, words[i]);
        }
    }
}

int main() {
    char text[] = "The quick brown fox jumps over the lazy dog";
    char words[] = "the quick brown fox jumps over the lazy dog";
    char *words_array[5];

    // Split the text into words
    char *ptr = strtok(text, " ");
    int i = 0;

    while (ptr != NULL && i < 5) {
        words_array[i++] = ptr;
        ptr = strtok(NULL, " ");
    }

    // Calculate the frequency of each word
    int frequency[5];

    for (i = 0; i < 5; i++) {
        frequency[i] = calculate_frequency(words_array[i], text);
    }

    // Print the top 5 most frequent words
    print_top_5(text, words_array);

    return 0;
}