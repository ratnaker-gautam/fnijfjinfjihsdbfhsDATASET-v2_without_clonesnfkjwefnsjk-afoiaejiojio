//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word_t {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    char line[1024];
    int line_num = 0;
    struct word_t words[MAX_WORDS];
    memset(words, 0, sizeof(words));

    while (fgets(line, sizeof(line), file)!= NULL) {
        line_num++;
        char *word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            int len = strlen(word);
            if (len >= MAX_WORD_LENGTH) {
                len = MAX_WORD_LENGTH - 1;
            }
            strncpy(words[hash(word) % MAX_WORDS].word, word, len);
            words[hash(word) % MAX_WORDS].count++;
            word = strtok(NULL, ",.!?;:");
        }
    }

    fclose(file);

    printf("Line %d has the most positive sentiment:\n", find_most_positive_line(words));

    return 0;
}

int hash(char *word) {
    int hash = 0;
    int i = 0;
    while (word[i]!= '\0') {
        hash += tolower(word[i]);
        i++;
    }
    return hash;
}

int find_most_positive_line(struct word_t words[]) {
    int max_count = 0;
    int max_line = 0;

    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > max_count) {
            max_count = words[i].count;
            max_line = i;
        }
    }

    return max_line;
}