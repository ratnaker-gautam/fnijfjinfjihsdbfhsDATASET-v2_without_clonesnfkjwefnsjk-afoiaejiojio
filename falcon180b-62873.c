//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20
#define MAX_USERS 10

typedef struct {
    char name[20];
    int id;
    int score;
} User;

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

void initWords(Word words[]) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].length = rand() % MAX_WORD_LENGTH + 4;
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
    Word words[MAX_WORDS];
    initWords(words);

    int numUsers;
    printf("Enter the number of users: ");
    scanf("%d", &numUsers);

    User users[MAX_USERS];
    int i;
    for (i = 0; i < numUsers; i++) {
        printf("Enter the name of user %d: ", i + 1);
        scanf("%s", users[i].name);
        users[i].id = i + 1;
        users[i].score = 0;
    }

    int numRounds;
    printf("Enter the number of rounds: ");
    scanf("%d", &numRounds);

    int round;
    for (round = 1; round <= numRounds; round++) {
        printf("\nRound %d:\n", round);
        int i;
        for (i = 0; i < numUsers; i++) {
            printf("%s's turn...\n", users[i].name);
            Word word = words[rand() % MAX_WORDS];
            printf("Type %s...\n", word.word);
            int j;
            for (j = 0; j < word.length; j++) {
                char ch = getchar();
                if (ch!= word.word[j]) {
                    break;
                }
            }
            if (j == word.length) {
                users[i].score++;
            }
        }
        printf("\n");
    }

    printf("Final scores:\n");
    for (i = 0; i < numUsers; i++) {
        printf("%s: %d\n", users[i].name, users[i].score);
    }

    return 0;
}