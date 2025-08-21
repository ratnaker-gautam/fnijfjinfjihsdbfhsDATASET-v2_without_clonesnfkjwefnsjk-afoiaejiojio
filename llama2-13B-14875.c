//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORD_LENGTH 20
#define HASH_TABLE_SIZE 1000

struct word {
    char *word;
    int frequency;
};

typedef struct word Word;

int main() {
    // Initialize hash table
    Word *hash_table[HASH_TABLE_SIZE];
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        hash_table[i] = NULL;
    }

    // Open log file
    FILE *log_file = fopen("log.txt", "r");
    if (log_file == NULL) {
        perror("Error opening log file");
        return 1;
    }

    // Read log file line by line
    char line[1024];
    while (fgets(line, 1024, log_file) != NULL) {
        // Tokenize line into words
        char *words[5];
        char *token = strtok(line, " ");
        int i = 0;
        while (token != NULL && i < 5) {
            words[i++] = token;
            token = strtok(NULL, " ");
        }

        // Add words to hash table
        Word *word = (Word *) malloc(sizeof(Word));
        word->word = words[0];
        word->frequency = 1;
        hash_table[word->word[0] - 'a'] = word;

        // Increment frequency for each word
        for (int j = 1; j < i; j++) {
            Word *existing_word = hash_table[words[j][0] - 'a'];
            if (existing_word != NULL) {
                existing_word->frequency++;
            } else {
                Word *new_word = (Word *) malloc(sizeof(Word));
                new_word->word = words[j];
                new_word->frequency = 1;
                hash_table[words[j][0] - 'a'] = new_word;
            }
        }
    }

    // Print top 5 most frequent words
    int top_frequency = 0;
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        Word *word = hash_table[i];
        if (word->frequency > top_frequency) {
            top_frequency = word->frequency;
        }
    }
    for (int i = 0; i < 5; i++) {
        Word *word = hash_table[top_frequency - (i * 2)];
        printf("%d. %s (%d times)\n", i + 1, word->word, word->frequency);
    }

    // Close log file
    fclose(log_file);

    return 0;
}