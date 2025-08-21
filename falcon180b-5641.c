//Falcon-180B DATASET v1.0 Category: Data mining ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 5000
#define MAX_WORD_LENGTH 100
#define NUM_BUCKETS 26

typedef struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct word_bucket {
    WordCount words[MAX_WORDS];
    int count;
} WordBucket;

void init_word_bucket(WordBucket* bucket) {
    memset(bucket, 0, sizeof(WordBucket));
}

int hash(char* word) {
    int hash_value = 0;
    int len = strlen(word);
    for (int i = 0; i < len; i++) {
        if (isalpha(word[i])) {
            hash_value += tolower(word[i]) - 'a';
        }
    }
    return hash_value % NUM_BUCKETS;
}

void insert_word(WordBucket* bucket, char* word) {
    int hash_value = hash(word);
    WordCount* wc = &bucket->words[hash_value];
    while (wc->count >= MAX_WORD_LENGTH) {
        wc++;
    }
    strcpy(wc->word, word);
    wc->count++;
    bucket->count++;
}

void print_word_counts(WordBucket* bucket) {
    for (int i = 0; i < NUM_BUCKETS; i++) {
        WordCount* wc = &bucket->words[i];
        while (wc->count > 0) {
            printf("%s %d\n", wc->word, wc->count);
            wc++;
        }
    }
}

int main() {
    char filename[100];
    printf("Enter the name of the input file: ");
    scanf("%s", filename);

    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    WordBucket bucket;
    init_word_bucket(&bucket);

    char word[MAX_WORD_LENGTH];
    while (fscanf(fp, "%s", word)!= EOF) {
        insert_word(&bucket, word);
    }

    fclose(fp);

    printf("Word Counts:\n");
    print_word_counts(&bucket);

    return 0;
}