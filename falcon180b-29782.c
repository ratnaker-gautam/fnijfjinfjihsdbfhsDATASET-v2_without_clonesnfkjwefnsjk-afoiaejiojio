//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 5000
#define MAX_WORD_LENGTH 20
#define MAX_USERS 100

typedef struct {
    char name[20];
    int score;
    int time;
} user_t;

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} word_t;

user_t users[MAX_USERS];
word_t words[MAX_WORDS];

int main() {
    int num_users, num_words, i, j;
    char input[100];
    time_t start_time, end_time;

    printf("Enter number of users: ");
    scanf("%d", &num_users);

    for (i = 0; i < num_users; i++) {
        printf("Enter name of user %d: ", i+1);
        scanf("%s", users[i].name);
    }

    printf("Enter number of words: ");
    scanf("%d", &num_words);

    for (i = 0; i < num_words; i++) {
        printf("Enter word %d: ", i+1);
        scanf("%s", words[i].word);
        words[i].length = strlen(words[i].word);
    }

    for (i = 0; i < num_users; i++) {
        printf("User %s, your turn to type:\n", users[i].name);
        for (j = 0; j < num_words; j++) {
            printf("%s\n", words[j].word);
        }
        start_time = time(NULL);
        while (1) {
            scanf("%s", input);
            if (strcmp(input, words[j].word) == 0) {
                users[i].score++;
                break;
            } else if (strcmp(input, "backspace") == 0) {
                if (j > 0) {
                    j--;
                }
            } else if (strcmp(input, "enter") == 0) {
                end_time = time(NULL);
                users[i].time = difftime(end_time, start_time);
                break;
            }
        }
    }

    printf("Results:\n");
    for (i = 0; i < num_users; i++) {
        printf("User %s: Score %d, Time %d seconds\n", users[i].name, users[i].score, users[i].time);
    }

    return 0;
}