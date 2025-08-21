//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int score = 0;
    int wrong = 0;
    int total = 0;
    int time_left = 60;
    char word[100];
    char input[100];
    int len;
    int i;

    srand(time(NULL));
    for (i = 0; i < 10; i++) {
        len = rand() % 10 + 1;
        sprintf(word, "word%d", i);
        strcat(word, " ");
        for (int j = 0; j < len; j++) {
            int c = rand() % 26 + 'a';
            strcat(word, &c);
        }
        strcat(word, " ");
    }

    for (i = 0; i < 10; i++) {
        printf("Word %d: %s\n", i + 1, word[i]);
    }

    printf("Press enter to start the test\n");
    scanf("%s", input);

    while (time_left > 0) {
        printf("Type the word %s: ", word[total]);
        fgets(input, 100, stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, word[total]) == 0) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Incorrect!\n");
            wrong++;
        }

        total++;
        if (total == 10) {
            break;
        }

        time_left--;
    }

    printf("\nTest complete!\n");
    printf("Score: %d\n", score);
    printf("Wrong: %d\n", wrong);

    return 0;
}