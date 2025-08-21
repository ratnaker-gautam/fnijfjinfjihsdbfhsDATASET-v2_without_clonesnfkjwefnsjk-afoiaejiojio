//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: scalable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#define MAX_WORD_LEN 20
#define MAX_LINE_LEN 100

void process_text(char *text) {
    char *words[10];
    int i, j, word_count = 0;

    // Tokenize the text into words
    for (i = 0; text[i] != '\0'; i++) {
        if (isalpha(text[i])) {
            words[word_count++] = text + i;
            while (isalnum(text[i + 1]) && i + 1 < strlen(text)) {
                i++;
            }
            words[word_count++] = text + i;
        }
    }

    // Calculate the average word length
    int sum = 0;
    for (i = 0; i < word_count; i++) {
        sum += strlen(words[i]);
    }
    double avg = (double)sum / word_count;

    // Calculate the standard deviation of word lengths
    int dev = 0;
    for (i = 0; i < word_count; i++) {
        int diff = strlen(words[i]) - avg;
        dev += diff * diff;
    }
    dev = sqrt(dev / word_count);

    // Print the results
    for (i = 0; i < word_count; i++) {
        printf("%d. %s (%d characters, %2.2f std dev)\n",
            i + 1, words[i], strlen(words[i]), dev);
    }
}

int main() {
    char text[] = "The quick brown fox jumps over the lazy dog.";
    process_text(text);
    return 0;
}