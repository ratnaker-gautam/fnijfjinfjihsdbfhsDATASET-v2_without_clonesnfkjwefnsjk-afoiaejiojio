//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 50
#define SPAM_THRESHOLD 3
#define DICTIONARY_FILE "dictionary.txt"

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} word_count_t;

int is_spam(char* message) {
    FILE* fp = fopen(DICTIONARY_FILE, "r");
    if (fp == NULL) {
        printf("Error: unable to open dictionary file.\n");
        exit(EXIT_FAILURE);
    }

    word_count_t words[1000];
    memset(words, 0, sizeof(word_count_t) * 1000);

    char word[MAX_WORD_LEN];
    while (fscanf(fp, "%s", word)!= EOF) {
        for (int i = 0; i < strlen(word); i++) {
            word[i] = tolower(word[i]);
        }
        int index = hash(word);
        words[index].word[strlen(words[index].word)] = '\0';
        strcat(words[index].word, word);
        words[index].count++;
    }

    fclose(fp);

    int spam_count = 0;
    char* token = strtok(message, " ");
    while (token!= NULL) {
        int index = hash(token);
        word_count_t* word_count = &words[index];
        if (word_count->count >= SPAM_THRESHOLD) {
            spam_count++;
        }
        token = strtok(NULL, " ");
    }

    return spam_count >= 3? 1 : 0;
}

int hash(char* word) {
    int sum = 0;
    for (int i = 0; i < strlen(word); i++) {
        sum += tolower(word[i]);
    }
    return sum % 1000;
}

int main() {
    char message[1000];
    printf("Enter message: ");
    fgets(message, sizeof(message), stdin);

    if (is_spam(message)) {
        printf("Message is spam.\n");
    } else {
        printf("Message is not spam.\n");
    }

    return 0;
}