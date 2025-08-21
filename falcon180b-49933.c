//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 1000
#define WORD_LENGTH 10

int main() {
    char words[MAX_WORDS][WORD_LENGTH];
    int num_words = 0;
    FILE *file;
    char word[WORD_LENGTH];
    int i, j, k = 0, correct = 0, incorrect = 0, total = 0;
    int speed = 0, accuracy = 0;
    int start_time, end_time;

    srand(time(NULL));
    for (i = 0; i < MAX_WORDS; i++) {
        words[i][0] = '\0';
    }

    file = fopen("words.txt", "r");
    if (file == NULL) {
        printf("Error: File not found.\n");
        return 1;
    }

    while (fscanf(file, "%s", word)!= EOF) {
        for (j = 0; j < WORD_LENGTH && word[j]!= '\0'; j++) {
            words[num_words][j] = word[j];
        }
        num_words++;
    }

    fclose(file);

    printf("Enter your name: ");
    scanf("%s", words[0]);

    start_time = clock();
    for (i = 1; i <= num_words; i++) {
        printf("Word %d: ", i);
        scanf("%s", words[i]);
        k = 0;
        while (words[i][k]!= '\0') {
            if (words[i][k]!= words[0][k]) {
                incorrect++;
                break;
            }
            k++;
        }
        if (k == WORD_LENGTH) {
            correct++;
        }
        total++;
    }

    end_time = clock();
    speed = (int) ((double) total / (double) (end_time - start_time) * 60);
    accuracy = (int) ((double) correct / total * 100);

    printf("\nResults:\n");
    printf("Total words: %d\n", total);
    printf("Correct words: %d\n", correct);
    printf("Incorrect words: %d\n", incorrect);
    printf("Accuracy: %d%%\n", accuracy);
    printf("Speed: %d WPM\n", speed);

    return 0;
}