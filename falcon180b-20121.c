//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} Word;

Word words[MAX_WORDS];
int num_words = 0;

void add_word(char* word) {
    if (num_words >= MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }

    strcpy(words[num_words].word, word);
    words[num_words].count = 0;
    num_words++;
}

void train(char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    char line[MAX_WORD_LEN];
    while (fgets(line, sizeof(line), file)) {
        char* word = strtok(line, " ");
        while (word!= NULL) {
            add_word(word);
            word = strtok(NULL, " ");
        }
    }

    fclose(file);
}

int is_spam(char* message) {
    int total_words = 0;
    int spam_words = 0;

    char* word = strtok(message, " ");
    while (word!= NULL) {
        total_words++;

        Word* w = NULL;
        for (int i = 0; i < num_words; i++) {
            if (strcmp(words[i].word, word) == 0) {
                w = &words[i];
                break;
            }
        }

        if (w!= NULL) {
            w->count++;
            if (w->count > 3) {
                spam_words++;
            }
        }

        word = strtok(NULL, " ");
    }

    if (spam_words > total_words / 2) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    train("training_data.txt");

    char message[MAX_WORD_LEN];
    printf("Enter message: ");
    fgets(message, sizeof(message), stdin);

    int is_spam_result = is_spam(message);

    if (is_spam_result) {
        printf("Message is spam.\n");
    } else {
        printf("Message is not spam.\n");
    }

    return 0;
}