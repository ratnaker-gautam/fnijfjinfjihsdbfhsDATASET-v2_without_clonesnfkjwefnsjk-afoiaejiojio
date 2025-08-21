//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_WORDS 100
#define TIME_LIMIT 30 // seconds

void print_instructions() {
    printf("Typing Speed Test\n");
    printf("==================\n");
    printf("Type the following words as fast as you can.\n");
    printf("You have %d seconds to complete the test.\n\n", TIME_LIMIT);
}

void generate_words(char words[MAX_WORDS][20]) {
    const char *sample_words[] = {
        "apple", "banana", "cherry", "date", "elderberry",
        "fig", "grape", "honeydew", "kiwi", "lemon"
    };

    srand(time(NULL));
    for (int i = 0; i < MAX_WORDS; ++i) {
        strcpy(words[i], sample_words[rand() % 10]);
    }
}

void print_words(char words[MAX_WORDS][20]) {
    for (int i = 0; i < MAX_WORDS; ++i) {
        printf("%s ", words[i]);
    }
    printf("\n");
}

int count_words_typed(char *input) {
    int count = 0;
    char *token = strtok(input, " ");
    while (token != NULL) {
        count++;
        token = strtok(NULL, " ");
    }
    return count;
}

void clear_input_buffer() {
    while (getchar() != '\n');
}

int main() {
    char words[MAX_WORDS][20];
    char user_input[1000];
    int words_typed;
    time_t start, end;

    print_instructions();
    generate_words(words);
    print_words(words);

    printf("\nStart typing now...\n");
    time(&start);
    
    fgets(user_input, sizeof(user_input), stdin);
    time(&end);

    double time_taken = difftime(end, start);
    if (time_taken < TIME_LIMIT) {
        printf("You finished in %.2f seconds.\n", time_taken);
    } else {
        printf("Time's up! You took too long.\n");
    }

    words_typed = count_words_typed(user_input);
    double wpm = (words_typed / time_taken) * 60;

    printf("Words typed: %d\n", words_typed);
    printf("Your typing speed: %.2f words per minute.\n", wpm);

    return 0;
}