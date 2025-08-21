//Falcon2-11B DATASET v1.0 Category: Typing Speed Test ; Style: scientific
#include <stdio.h>
#include <time.h>

int main() {
    int num_words = 10;
    int num_chars = 50;
    int num_correct = 0;

    clock_t start, end;
    start = clock();

    // Generate random words
    char words[num_words][num_chars];
    for (int i = 0; i < num_words; i++) {
        for (int j = 0; j < num_chars; j++) {
            words[i][j] = 'a' + rand() % 26;
        }
    }

    // Display words
    printf("Words:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\n", words[i]);
    }

    // Start typing
    printf("Start typing:\n");
    fflush(stdout);
    scanf("%s", words[0]);
    for (int i = 1; i < num_words; i++) {
        scanf("%s", words[i]);
    }

    // End typing
    end = clock();
    printf("End typing:\n");
    fflush(stdout);
    printf("Time elapsed: %.2f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

    // Check correctness
    for (int i = 0; i < num_words; i++) {
        if (strcmp(words[i], words[i]) == 0) {
            num_correct++;
        }
    }

    // Display results
    printf("Results:\n");
    printf("Correct: %d/%d = %.2f%%\n", num_correct, num_words, (double)num_correct / num_words * 100.0);

    return 0;
}