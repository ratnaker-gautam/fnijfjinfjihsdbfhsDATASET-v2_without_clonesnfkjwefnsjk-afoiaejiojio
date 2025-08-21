//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/time.h>

#define WORD_COUNT 200
#define WORD_MAX_LENGTH 20

struct Word {
    char word[WORD_MAX_LENGTH];
    int length;
};

struct Test {
    struct Word words[WORD_COUNT];
    int word_count;
    int total_length;
};

void generate_test(struct Test *test) {
    FILE *fp = fopen("/usr/share/dict/words", "r");

    if (!fp) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }

    int i = 0;
    char line[WORD_MAX_LENGTH + 1];

    while (fgets(line, sizeof line, fp)) {
        line[strlen(line) - 1] = '\0';  // remove newline

        if (strlen(line) < WORD_MAX_LENGTH) {
            strcpy(test->words[i].word, line);
            test->words[i].length = strlen(line);
            i++;
        }

        if (i >= WORD_COUNT) {
            break;
        }
    }

    fclose(fp);

    test->word_count = i;
    test->total_length = 0;

    for (i = 0; i < test->word_count; i++) {
        test->total_length += test->words[i].length;
    }
}

void print_test(struct Test *test) {
    for (int i = 0; i < test->word_count; i++) {
        printf("%s ", test->words[i].word);
    }

    printf("\n");
}

int main(void) {
    struct Test test;
    generate_test(&test);

    printf("Type the following text as fast as you can:\n");
    print_test(&test);

    struct timeval start, end;

    printf("Press enter to start\n");
    getchar();

    gettimeofday(&start, NULL);
    char input[test.total_length + 1];
    fgets(input, sizeof input, stdin);
    gettimeofday(&end, NULL);

    long elapsed_time = (end.tv_sec - start.tv_sec) * 1000 + (end.tv_usec - start.tv_usec) / 1000;

    int correct_count = 0;
    for (int i = 0; i < test.word_count; i++) {
        char *start = input + strlen(input) - test.words[i].length;

        if (!strcmp(start, test.words[i].word)) {
            correct_count++;
        }
    }

    double wpm = (double)correct_count * 60 / elapsed_time;

    printf("Your typing speed is %f WPM\n", wpm);

    return 0;
}