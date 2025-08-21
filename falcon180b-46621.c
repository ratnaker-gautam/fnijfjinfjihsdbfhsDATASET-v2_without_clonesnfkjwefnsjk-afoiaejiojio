//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 30

char words[MAX_WORDS][MAX_WORD_LENGTH];
int num_words;
double avg_wpm;

void load_words() {
    FILE *fp = fopen("words.txt", "r");
    if (fp == NULL) {
        printf("Error: unable to open words.txt\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    int i = 0;
    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        int len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[--len] = '\0';
        }
        strcpy(words[i], line);
        i++;
    }

    num_words = i;
    fclose(fp);
}

void start_test() {
    printf("Starting test...\n");
    time_t start_time = time(NULL);

    for (int i = 0; i < num_words; i++) {
        printf("%s\n", words[i]);
        fflush(stdout);
        double elapsed = difftime(time(NULL), start_time);
        if (elapsed >= 1) {
            avg_wpm = (double)i / elapsed;
            break;
        }
    }

    printf("Test complete.\n");
}

int main() {
    load_words();
    start_test();

    printf("Words per minute: %.2f\n", avg_wpm);

    return 0;
}