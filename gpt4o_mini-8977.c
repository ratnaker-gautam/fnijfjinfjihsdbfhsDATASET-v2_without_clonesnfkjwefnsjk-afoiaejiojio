//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <unistd.h>

#define MAX_WORDS 50
#define MAX_WORD_LENGTH 15
#define BUFFER_SIZE 1024

typedef struct {
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int word_count;
} WordList;

void load_words(WordList *word_list) {
    // Sample words for the typing test
    const char *source_words[] = {
        "example", "program", "speed", "test", "typing", "words", 
        "performance", "challenge", "decentralized", "interface", 
        "functionality", "efficiency", "algorithmic", "syntax", 
        "data", "structure", "pointer", "array", "character", 
        "instruction", "compile", "declaration", "header", 
        "library", "development", "implementation", "debugging", 
        "optimization", "variable", "constant", "condition", 
        "iteration", "recursion", "memory", "allocation", "free", 
        "input", "output", "stream", "console", "error", 
        "exception", "format", "buffer", "slice", "merge", 
        "sort", "search", "queue", "stack", "tree",
        "graph", "hash", "map", "set", "link",
        "node", "element", "function", "variable"
    };

    word_list->word_count = sizeof(source_words) / sizeof(source_words[0]);
    for (int i = 0; i < word_list->word_count; i++) {
        strncpy(word_list->words[i], source_words[i], MAX_WORD_LENGTH);
    }
}

void shuffle_words(WordList *word_list) {
    srand(time(NULL));
    for (int i = word_list->word_count - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        char temp[MAX_WORD_LENGTH];
        strcpy(temp, word_list->words[i]);
        strcpy(word_list->words[i], word_list->words[j]);
        strcpy(word_list->words[j], temp);
    }
}

void display_words(WordList *word_list) {
    printf("Type the following words as quickly as possible:\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (i < word_list->word_count) {
            printf("%s ", word_list->words[i]);
        }
    }
    printf("\n\n");
}

double calculate_time_taken(clock_t start, clock_t end) {
    return ((double)(end - start)) / CLOCKS_PER_SEC;
}

void get_user_input(char *input, int length) {
    printf("Your input: ");
    fgets(input, length, stdin);
    input[strcspn(input, "\n")] = 0;  // Remove trailing newline
}

int compare_input(WordList *word_list, char *input) {
    char temp[BUFFER_SIZE];
    strcpy(temp, input);
    char *token = strtok(temp, " ");
    int correct_words = 0;

    for (int i = 0; i < word_list->word_count && token != NULL; i++) {
        if (strcasecmp(token, word_list->words[i]) == 0) {
            correct_words++;
        }
        token = strtok(NULL, " ");
    }
    return correct_words;
}

void display_results(int correct_words, double time_taken) {
    printf("You typed %d out of %d words correctly.\n", correct_words, MAX_WORDS);
    printf("Time taken: %.2f seconds.\n", time_taken);
    printf("Your typing speed: %.2f words per minute.\n",
           (correct_words / time_taken) * 60);
}

int main() {
    WordList word_list;
    char user_input[BUFFER_SIZE];

    load_words(&word_list);
    shuffle_words(&word_list);
    display_words(&word_list);

    clock_t start_time = clock();
    get_user_input(user_input, BUFFER_SIZE);
    clock_t end_time = clock();

    double time_taken = calculate_time_taken(start_time, end_time);
    int correct_words = compare_input(&word_list, user_input);

    display_results(correct_words, time_taken);

    return 0;
}