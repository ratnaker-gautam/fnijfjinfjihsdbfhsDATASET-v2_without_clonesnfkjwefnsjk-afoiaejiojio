//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 500
#define MAX_WORD_LENGTH 50
#define MAX_USERS 10

typedef struct {
    char username[20];
    int score;
} user_t;

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} word_t;

void init_words(word_t words[MAX_WORDS]) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].length = rand() % 10 + 5;
        words[i].word[0] = 'a' + rand() % 26;
        int j;
        for (j = 1; j < words[i].length; j++) {
            words[i].word[j] = 'a' + rand() % 26;
        }
        words[i].word[words[i].length] = '\0';
    }
}

int main() {
    srand(time(NULL));
    word_t words[MAX_WORDS];
    init_words(words);
    int num_users = 0;
    user_t users[MAX_USERS];
    while (num_users < MAX_USERS) {
        printf("Enter your username (max 20 characters): ");
        scanf("%s", users[num_users].username);
        if (strlen(users[num_users].username) > 20) {
            printf("Username too long.\n");
            continue;
        }
        num_users++;
    }
    int i, j;
    for (i = 0; i < num_users; i++) {
        printf("Welcome, %s!\n", users[i].username);
        int score = 0;
        int num_words = 0;
        while (num_words < 10) {
            int word_index = rand() % MAX_WORDS;
            while (num_words < 10 && users[i].score >= words[word_index].length) {
                word_index = rand() % MAX_WORDS;
            }
            if (num_words >= 10) {
                break;
            }
            printf("Type the word '%s': ", words[word_index].word);
            char input[MAX_WORD_LENGTH];
            scanf("%s", input);
            int correct = 1;
            int k;
            for (k = 0; k < words[word_index].length; k++) {
                if (input[k]!= words[word_index].word[k]) {
                    correct = 0;
                    break;
                }
            }
            if (correct) {
                score++;
            }
            num_words++;
        }
        users[i].score = score;
        printf("Your final score is %d out of 10.\n", score);
    }
    return 0;
}