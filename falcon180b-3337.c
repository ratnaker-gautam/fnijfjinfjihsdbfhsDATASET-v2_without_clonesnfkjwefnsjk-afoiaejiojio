//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 1000000 // Maximum number of words to store in the hash table
#define HASH_SIZE 1000000 // Size of the hash table
#define THRESHOLD 0.5 // Spam threshold (probability of being spam)

typedef struct {
    char word[20];
    int count;
} WordCount;

typedef struct {
    WordCount *table;
    int size;
} HashTable;

HashTable *createHashTable() {
    HashTable *table = malloc(sizeof(HashTable));
    table->table = malloc(HASH_SIZE * sizeof(WordCount));
    table->size = HASH_SIZE;
    memset(table->table, 0, HASH_SIZE * sizeof(WordCount));
    return table;
}

int hash(char *word) {
    int sum = 0;
    for (int i = 0; i < strlen(word); i++) {
        sum += tolower(word[i]);
    }
    return sum % HASH_SIZE;
}

void addWord(HashTable *table, char *word) {
    int index = hash(word);
    WordCount *count = &table->table[index];
    if (count->word[0] == '\0') {
        strcpy(count->word, word);
        count->count = 1;
    } else if (strcmp(word, count->word) == 0) {
        count->count++;
    }
}

double calculateSpamProbability(HashTable *table, char *email) {
    int spamWords = 0;
    int totalWords = 0;
    char word[20];
    char *token = strtok(email, " \n\r\t.,!?;:");
    while (token!= NULL) {
        if (strlen(token) > 2) {
            totalWords++;
            if (hash(token) % HASH_SIZE == hash(token)) { // Check if word is in the hash table
                WordCount *count = &table->table[hash(token)];
                if (count->word[0]!= '\0' && strcmp(token, count->word) == 0) {
                    spamWords++;
                }
            }
        }
        token = strtok(NULL, " \n\r\t.,!?;:");
    }
    return (double) spamWords / totalWords;
}

int main() {
    HashTable *table = createHashTable();
    char email[1000];
    FILE *fp = fopen("spam_emails.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }
    while (fgets(email, sizeof(email), fp)!= NULL) {
        addWord(table, email);
    }
    fclose(fp);

    fp = fopen("test_email.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }
    while (fgets(email, sizeof(email), fp)!= NULL) {
        double probability = calculateSpamProbability(table, email);
        if (probability >= THRESHOLD) {
            printf("Spam detected!\n");
        } else {
            printf("Not spam.\n");
        }
    }
    fclose(fp);
    return 0;
}