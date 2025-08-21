//Falcon2-11B DATASET v1.0 Category: Text Summarizer ; Style: rigorous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to summarize text based on word count
void summarize_text(char *text, int word_count) {
    // Split the text into words
    char *words[word_count];
    int num_words = 0;
    char *word = strtok(text, " ");
    while (word!= NULL) {
        words[num_words] = word;
        num_words++;
        word = strtok(NULL, " ");
    }
    
    // Sort the words based on frequency
    int *frequency = (int *)malloc(sizeof(int) * num_words);
    int freq_sum = 0;
    int max_freq = 0;
    for (int i = 0; i < num_words; i++) {
        frequency[i] = 0;
    }
    for (int i = 0; i < num_words; i++) {
        for (int j = 0; j < num_words; j++) {
            if (strcmp(words[i], words[j]) == 0) {
                frequency[i]++;
                frequency[j]++;
            }
        }
        if (frequency[i] > max_freq) {
            max_freq = frequency[i];
        }
        freq_sum += frequency[i];
    }
    
    // Create a summary based on frequency and word count
    char summary[word_count];
    for (int i = 0; i < word_count; i++) {
        if (frequency[i] > 0) {
            sprintf(summary, "%s %d %d", words[i], frequency[i], max_freq);
            strcat(summary, "\n");
        }
    }
    
    // Print the summary
    printf("%s\n", summary);
}

int main() {
    char text[] = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.";
    int word_count = 100;
    summarize_text(text, word_count);
    return 0;
}