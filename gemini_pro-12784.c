//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TEXT_SIZE 1024
#define TEST_DURATION 60

char text[TEXT_SIZE];
char input[TEXT_SIZE];
int text_idx = 0;
int input_idx = 0;
int start_time;

void init_text() {
    FILE *fp = fopen("text.txt", "r");
    if (fp == NULL) {
        printf("Error opening text file\n");
        exit(1);
    }
    fread(text, sizeof(char), TEXT_SIZE, fp);
    fclose(fp);
}

void start_test() {
    start_time = time(NULL);
    printf("Type the following text as quickly and accurately as you can:\n\n");
    printf("%s\n", text);
}

void check_input() {
    if (input[input_idx] == text[text_idx]) {
        printf(".");
        text_idx++;
        input_idx++;
        if (text_idx >= TEXT_SIZE) {
            printf("\n\nTest complete!\n");
            double elapsed_time = difftime(time(NULL), start_time);
            int errors = 0;
            for (int i = 0; i < TEXT_SIZE; i++) {
                if (input[i] != text[i]) {
                    errors++;
                }
            }
            double wpm = (TEXT_SIZE / 5.0) / elapsed_time * 60.0;
            printf("Words per minute: %.2f\n", wpm);
            printf("Errors: %d\n", errors);
            exit(0);
        }
    } else {
        printf("Incorrect input. Try again.\n");
    }
}

int main() {
    init_text();
    start_test();
    while (1) {
        input[input_idx] = getchar();
        check_input();
    }
    return 0;
}