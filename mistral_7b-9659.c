//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define N 100000
#define M 1000

char names[N][M];
char temp[M];
int i, j, k;

void swap(char *a, char *b) {
    char c = *a;
    *a = *b;
    *b = c;
}

void bubbleSort(char strArray[N][M]) {
    for (i = 0; i < N - 1; i++) {
        for (j = 0; j < N - i - 1; j++) {
            if (strncmp(strArray[j], strArray[j + 1], M) > 0) {
                swap(&strArray[j][0], &strArray[j + 1][0]);
            }
        }
    }
}

int main() {
    clock_t start, end;
    double time_spent;

    srand(time(NULL));

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            names[i][j] = 'a' + rand() % 26;
        }
        names[i][M] = '\0';
    }

    start = clock();
    bubbleSort(names);
    end = clock();

    time_spent = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Bubble Sort took %.9fs to complete.\n", time_spent);

    return 0;
}