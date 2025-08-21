//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int length = 200;
    int correct = 0;
    int wrong = 0;
    int missed = 0;
    int speed = 0;
    int accuracy = 0;
    char sentence[length];
    char user_input[length];
    char *words[] = {"apple", "banana", "cherry", "date", "elderberry", "fig", "grape", "honeydew", "kiwi", "lemon", "mango", "nectarine", "orange", "pear", "quince", "raspberry", "strawberry", "tangerine", "watermelon", "xylophone", "yogurt", "zucchini"};
    int num_words = sizeof(words) / sizeof(char *);
    int i, j;
    int start_time, end_time;

    srand(time(NULL));
    for (i = 0; i < length; i++) {
        sentence[i] = 'a' + rand() % 26;
    }
    sentence[length - 1] = '\0';

    printf("Welcome to the Typing Speed Test!\n");
    printf("You will be typing the following sentence:\n%s\n", sentence);
    printf("Press enter to begin...\n");
    scanf("%*c");

    start_time = clock();
    while ((user_input[0] = getchar())!= '\n') {
        if (user_input[0] == sentence[0]) {
            for (i = 0, j = 0; i < length && j < length; i++, j++) {
                if (user_input[i] == sentence[j]) {
                    correct++;
                } else {
                    wrong++;
                    break;
                }
            }
        } else {
            wrong++;
            break;
        }
    }
    end_time = clock();

    speed = (int) ((double) length / (double) (end_time - start_time) * 60);
    accuracy = (double) correct / length * 100;

    printf("\nYou finished typing in %d seconds.\n", speed);
    printf("Your accuracy is %.2f%%\n", accuracy);
    printf("You typed %d correct characters and %d wrong characters.\n", correct, wrong);

    return 0;
}