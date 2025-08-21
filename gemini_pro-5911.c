//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: medieval
// Hark, gentle coders, gather 'round,
// And witness a tale of benchmarking renown.
// In this realm of bytes, where speed does reign,
// We'll embark on a quest to measure its strain.

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a royal court, a humble array,
// To hold our knights and courtiers at bay.
int court[10000];

// Now, let us summon our trusty squire,
// To fill the court with knights, their names a fire.
void Squire_FillCourt() {
    int i;
    srand(time(NULL));

    for (i = 0; i < 10000; i++) {
        court[i] = rand() % 1000;
    }
}

// A brave knight, Sir Sort, we shall call,
// To order the court, standing tall.
void SirSort_BubbleSort() {
    int i, j;
    int temp;

    for (i = 0; i < 10000; i++) {
        for (j = 0; j < 9999; j++) {
            if (court[j] > court[j + 1]) {
                temp = court[j];
                court[j] = court[j + 1];
                court[j + 1] = temp;
            }
        }
    }
}

// A wise sage, Lady Time, we invoke,
// To measure the knight's speed, a task she'll provoke.
void LadyTime_MeasureSort() {
    clock_t start, end;
    double time_taken;

    start = clock();
    SirSort_BubbleSort();
    end = clock();

    time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("The sort took %.6f seconds to complete.\n", time_taken);
}

// Thus, the tale unfolds, a valiant quest,
// To benchmark the knight's speed, putting it to the test.
int main() {
    Squire_FillCourt();
    LadyTime_MeasureSort();

    return 0;
}