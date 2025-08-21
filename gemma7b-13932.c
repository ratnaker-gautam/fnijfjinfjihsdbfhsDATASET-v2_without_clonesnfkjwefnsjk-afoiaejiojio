//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: futuristic
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 100

typedef struct Word {
    char *word;
    int frequency;
} Word;

Word *words;

void analyze_text(char *text) {
    char *words_ptr = text;
    Word *curr_word = NULL;
    int word_count = 0;

    while (words_ptr) {
        char word[MAX_WORDS];
        int i = 0;

        // Tokenize the text
        while (words_ptr && *words_ptr && !isspace(*words_ptr)) {
            word[i++] = *words_ptr;
            words_ptr++;
        }

        word[i] = '\0';

        // Check if the word already exists
        for (curr_word = words; curr_word && strcmp(curr_word->word, word) != 0; curr_word++) {}

        // If the word doesn't exist, add it to the list
        if (!curr_word) {
            curr_word = malloc(sizeof(Word));
            curr_word->word = strdup(word);
            curr_word->frequency = 1;
            words = curr_word;
        } else {
            // Increment the word's frequency
            curr_word->frequency++;
        }

        word_count++;
    }

    // Calculate the spam score
    int spam_score = 0;
    for (curr_word = words; curr_word; curr_word++) {
        if (curr_word->frequency > 5) {
            spam_score++;
        }
    }

    // Print the spam score
    printf("Spam score: %d\n", spam_score);
}

int main() {
    analyze_text("This text contains many spam words, such as free, offer, and miracle. It also contains some legitimate words, such as the, a, and of.");

    return 0;
}