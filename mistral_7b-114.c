//MISTRAL-7B DATASET v1.0 Category: Text Summarizer ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define WORD_LEN 50
#define FREQUENCY_THRESHOLD 3

typedef struct {
    char word[WORD_LEN];
    int count;
} word_t;

void toLower(char *str) {
    int i;
    for (i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int isStopWord(const char *stopWords, int lenStopWords, const char *word) {
    int i;
    for (i = 0; i < lenStopWords; i++) {
        if (strcmp(stopWords + i * WORD_LEN, word) == 0) {
            return 1;
        }
    }
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (!fp) {
        perror("Error opening file");
        return 1;
    }

    word_t words[MAX_WORDS];
    int num_words = 0;
    char line[1024];

    while (fgets(line, sizeof(line), fp)) {
        toLower(line);
        char *token = strtok(line, " ,.!?\t\n");
        while (token) {
            int len = strlen(token);
            if (len > WORD_LEN - 1) {
                len = WORD_LEN - 1;
                token[len] = '\0';
            }
            int found = 0;
            for (int i = 0; i < num_words; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                if (num_words >= MAX_WORDS) {
                    printf("Too many unique words\n");
                    fclose(fp);
                    return 1;
                }
                strcpy(words[num_words].word, token);
                words[num_words].count = 1;
                num_words++;
            }
            token = strtok(NULL, " ,.!?\t\n");
        }
    }

    fclose(fp);

    int sum_chars = 0;
    printf("Summary:\n");
    for (int i = 0; i < num_words; i++) {
        if (words[i].count >= FREQUENCY_THRESHOLD) {
            printf("%s (%d)\n", words[i].word, words[i].count);
            sum_chars += strlen(words[i].word) * words[i].count;
        }
    }

    printf("Total characters in summary: %d\n", sum_chars);

    return 0;
}

const char *stopWords[] = {
    "a", "an", "and", "are", "as", "at", "be", "but", "by", "for", "from", "how",
    "in", "into", "is", "it", "its", "of", "on", "or", "such", "that", "the", "their",
    "these", "they", "this", "to", "was", "will", "with"
};

int main_stopWords = sizeof(stopWords) / sizeof(stopWords[0]);