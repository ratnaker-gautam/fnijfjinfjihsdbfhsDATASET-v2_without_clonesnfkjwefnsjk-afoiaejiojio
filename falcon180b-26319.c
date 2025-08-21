//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_WORD_LEN 50

// The main dictionary
char *dict[] = {"apple", "banana", "cherry", "date", "elderberry", "fig", "grape", "honeydew", "kiwi", "lemon", "mango", "nectarine", "orange", "pear", "quince", "raspberry", "strawberry", "tangerine", "watermelon"};
int dict_size = sizeof(dict) / sizeof(dict[0]);

bool is_word(char *word) {
    int len = strlen(word);
    if (len > MAX_WORD_LEN) return false;
    for (int i = 0; i < len; i++) {
        if (!isalpha(word[i])) return false;
    }
    return true;
}

// Function to check if a word is in the dictionary
bool check_dict(char *word) {
    for (int i = 0; i < dict_size; i++) {
        if (strcmp(word, dict[i]) == 0) return true;
    }
    return false;
}

// Function to be executed by each thread
void *check_word(void *arg) {
    char *word = (char *) arg;
    if (is_word(word)) {
        if (check_dict(word)) {
            printf("%s is spelled correctly.\n", word);
        } else {
            printf("%s is spelled incorrectly.\n", word);
        }
    }
}

int main() {
    char input[1000];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        // Split input into words
        char *word = strtok(input, ",.?!;:");
        while (word!= NULL) {
            // Check if word is valid
            if (is_word(word)) {
                // Create a thread to check the word
                pthread_t thread_id;
                pthread_create(&thread_id, NULL, check_word, (void *) word);
            }
            word = strtok(NULL, ",.?!;:");
        }
    }
    return 0;
}