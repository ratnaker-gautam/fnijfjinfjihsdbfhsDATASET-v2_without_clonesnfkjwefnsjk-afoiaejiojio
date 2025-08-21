//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void generate_random_string(char* str, int length) {
    const char alphanum[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
    for (int i = 0; i < length; i++) {
        str[i] = alphanum[rand() % (sizeof(alphanum) - 1)];
    }
    str[length - 1] = '\0';
}

int compare_strings(const void* a, const void* b) {
    const char* str1 = *(const char**)a;
    const char* str2 = *(const char**)b;
    return strcmp(str1, str2);
}

int main() {
    srand(time(NULL));

    char* words[MAX_WORDS];
    int num_words = 0;

    // Generate random words
    for (int i = 0; i < 10; i++) {
        char word[MAX_WORD_LENGTH];
        generate_random_string(word, rand() % (MAX_WORD_LENGTH - 1) + 1);
        words[num_words++] = strdup(word);
    }

    // Sort the words
    qsort(words, num_words, sizeof(char*), compare_strings);

    // Print the sorted words
    for (int i = 0; i < num_words; i++) {
        printf("%s\n", words[i]);
        free(words[i]);
    }

    return 0;
}