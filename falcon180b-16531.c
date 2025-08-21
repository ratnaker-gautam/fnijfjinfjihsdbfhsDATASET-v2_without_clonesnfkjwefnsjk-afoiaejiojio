//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: interoperable
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<stdbool.h>
#include<ctype.h>
#include<string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 10
#define TIME_LIMIT 60

struct word {
    char word[MAX_WORD_LEN];
    int len;
};

void init_words(struct word words[]) {
    int i = 0;
    for(i = 0; i < MAX_WORDS; i++) {
        words[i].len = rand() % MAX_WORD_LEN + 1;
        words[i].word[0] = rand() % 26 + 'a';
        for(int j = 1; j < words[i].len; j++) {
            words[i].word[j] = rand() % 26 + 'a';
        }
        words[i].word[words[i].len] = '\0';
    }
}

int main() {
    struct word words[MAX_WORDS];
    init_words(words);
    int score = 0;
    int correct_words = 0;
    int total_words = 0;
    int time_left = TIME_LIMIT;
    char input[MAX_WORD_LEN];

    printf("Welcome to Typing Speed Test\n");
    printf("You have %d seconds to type as many words as possible\n", TIME_LIMIT);
    printf("Press enter to start\n");
    getchar();

    while(time_left > 0 && total_words < MAX_WORDS) {
        struct word word = words[total_words];
        printf("%s ", word.word);
        fflush(stdout);
        if(scanf("%s", input)!= 1) {
            printf("\nInvalid input. Exiting...\n");
            return 0;
        }
        input[strcspn(input, "\n")] = '\0';
        if(strcmp(input, word.word) == 0) {
            correct_words++;
        }
        total_words++;
        score += correct_words * word.len;
        time_left--;
    }

    printf("\nTime's up! Your final score is %d\n", score);
    return 0;
}