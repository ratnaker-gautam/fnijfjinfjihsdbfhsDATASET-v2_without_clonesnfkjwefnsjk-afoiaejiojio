//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

struct word {
    char word[MAX_WORD_LENGTH];
    int length;
};

void generate_words(struct word words[], int num_words) {
    FILE *dict = fopen("dictionary.txt", "r");
    if (!dict) {
        printf("Error: could not open dictionary file.\n");
        exit(1);
    }

    int num_read = 0;
    while (num_read < num_words && fscanf(dict, "%s", words[num_read].word)!= EOF) {
        words[num_read].length = strlen(words[num_read].word);
        num_read++;
    }

    fclose(dict);
}

int main() {
    int num_words;
    printf("How many words do you want to type? ");
    scanf("%d", &num_words);

    if (num_words < 1 || num_words > MAX_WORDS) {
        printf("Invalid number of words.\n");
        return 1;
    }

    struct word words[num_words];
    generate_words(words, num_words);

    int total_chars = 0;
    int correct_chars = 0;
    int incorrect_chars = 0;

    clock_t start_time = clock();
    for (int i = 0; i < num_words; i++) {
        printf("Type word %d: ", i+1);
        char input[MAX_WORD_LENGTH];
        fgets(input, MAX_WORD_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0'; // remove newline character

        int len = strlen(input);
        if (len!= words[i].length) {
            incorrect_chars += len;
        } else if (strcmp(input, words[i].word) == 0) {
            correct_chars += len;
        } else {
            incorrect_chars += len;
        }

        total_chars += len;
    }

    clock_t end_time = clock();
    double elapsed_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    printf("Total characters typed: %d\n", total_chars);
    printf("Correct characters: %d\n", correct_chars);
    printf("Incorrect characters: %d\n", incorrect_chars);
    printf("Accuracy: %.2f%%\n", (100.0 * correct_chars) / total_chars);
    printf("Time taken: %.2f seconds\n", elapsed_time);

    return 0;
}