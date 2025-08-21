//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    char text[] = "The quick brown fox jumps over the lazy dog. ";
    int text_length = strlen(text);
    int words_per_minute = 0;
    int characters_per_minute = 0;
    int errors = 0;
    int start_time, end_time;

    printf("Welcome to the Typing Speed Test!\n");
    printf("Please type the following text:\n%s\n", text);

    start_time = clock();
    while (1) {
        char input[100];
        fgets(input, sizeof(input), stdin);
        int input_length = strlen(input);

        if (input_length == text_length) {
            int correct = 1;
            for (int i = 0; i < text_length; i++) {
                if (text[i]!= input[i]) {
                    correct = 0;
                    break;
                }
            }

            if (correct) {
                end_time = clock();
                double time_taken = (double)(end_time - start_time) / CLOCKS_PER_SEC;
                words_per_minute = (int)(60 / time_taken);
                characters_per_minute = (int)(text_length / time_taken);
                printf("Congratulations! You have completed the test.\n");
                printf("Your typing speed is %d words per minute and %d characters per minute.\n", words_per_minute, characters_per_minute);
                break;
            } else {
                errors++;
                printf("Incorrect!\n");
            }
        } else {
            errors++;
            printf("Incorrect!\n");
        }
    }

    return 0;
}