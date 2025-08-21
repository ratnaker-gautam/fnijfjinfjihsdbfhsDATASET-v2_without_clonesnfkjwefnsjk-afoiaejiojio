//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>

#define MAX_THREADS 10
#define MAX_ROWS 20
#define MAX_COLS 80

char ascii_art[MAX_ROWS][MAX_COLS];
int row, col;

void *thread_func(void *arg) {
    int i, j;
    char *text = (char *) arg;

    for (i = 0; i < strlen(text); i++) {
        if (text[i] == '\n') {
            row++;
            col = 0;
        } else {
            ascii_art[row][col++] = text[i];
        }
    }

    pthread_exit(NULL);
}

int main() {
    FILE *fp;
    char input_text[100000];
    pthread_t threads[MAX_THREADS];
    int num_threads = 0;

    fp = fopen("input.txt", "r");

    if (fp == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    while (fgets(input_text, sizeof(input_text), fp)!= NULL) {
        pthread_create(&threads[num_threads], NULL, thread_func, input_text);
        num_threads++;
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("ASCII art:\n");
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            if (ascii_art[i][j]!= '\0') {
                printf("%c", ascii_art[i][j]);
            }
        }
        printf("\n");
    }

    return 0;
}