//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20
#define MAX_USER_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

void generate_random_word(Word *word) {
    char letters[] = "abcdefghijklmnopqrstuvwxyz";
    int length = rand() % 10 + 1;
    memset(word->word, '\0', MAX_WORD_LENGTH);
    for (int i = 0; i < length; i++) {
        word->word[i] = letters[rand() % strlen(letters)];
    }
    word->length = length;
}

int compare_words(const void *a, const void *b) {
    const Word *word1 = a;
    const Word *word2 = b;
    return strcmp(word1->word, word2->word);
}

void print_words(Word words[], int num_words) {
    qsort(words, num_words, sizeof(Word), compare_words);
    for (int i = 0; i < num_words; i++) {
        printf("%s ", words[i].word);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int num_words = rand() % (MAX_WORDS - 1) + 1;
    Word words[MAX_WORDS];
    for (int i = 0; i < num_words; i++) {
        generate_random_word(&words[i]);
    }
    print_words(words, num_words);
    char user_input[MAX_USER_LENGTH];
    printf("Type the words as fast as you can:\n");
    fgets(user_input, MAX_USER_LENGTH, stdin);
    int user_words_count = strlen(user_input);
    int correct_words_count = 0;
    for (int i = 0; i < num_words; i++) {
        if (strstr(user_input, words[i].word)) {
            correct_words_count++;
        }
    }
    int accuracy = (correct_words_count * 100) / num_words;
    printf("You typed %d words correctly out of %d (%.2f%%).\n", correct_words_count, num_words, accuracy);
    return 0;
}