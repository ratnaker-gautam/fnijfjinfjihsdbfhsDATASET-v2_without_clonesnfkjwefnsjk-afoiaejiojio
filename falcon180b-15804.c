//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int is_spam(char *message) {
    FILE *fp = fopen("spam_words.txt", "r");
    char word[MAX_WORD_LENGTH];
    int count = 0;

    while (fscanf(fp, "%s", word)!= EOF) {
        int i;
        for (i = 0; i < strlen(message); i++) {
            if (tolower(message[i]) == tolower(word[0])) {
                int j;
                for (j = 0; j < strlen(word); j++) {
                    if (tolower(message[i + j])!= tolower(word[j])) {
                        break;
                    }
                }
                if (j == strlen(word)) {
                    count++;
                }
            }
        }
    }

    fclose(fp);

    return count;
}

void count_words(char *message, struct word_count words[]) {
    char *token = strtok(message, " ");
    int i = 0;

    while (token!= NULL) {
        if (i < MAX_WORDS) {
            strcpy(words[i].word, token);
            words[i].count = 1;
            i++;
        }
        token = strtok(NULL, " ");
    }
}

void print_word_counts(struct word_count words[]) {
    int i;

    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    char message[1000];
    struct word_count words[MAX_WORDS];

    printf("Enter a message: ");
    fgets(message, sizeof(message), stdin);

    count_words(message, words);
    printf("\nWord Counts:\n");
    print_word_counts(words);

    if (is_spam(message)) {
        printf("\n\nMessage is spam.\n");
    } else {
        printf("\n\nMessage is not spam.\n");
    }

    return 0;
}