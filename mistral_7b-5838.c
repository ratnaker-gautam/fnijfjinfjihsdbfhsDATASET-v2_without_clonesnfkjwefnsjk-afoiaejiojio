//MISTRAL-7B DATASET v1.0 Category: Typing Speed Test ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CHAR 256
#define NUM_WORDS 10
#define WORD_LENGTH (int)(MAX_CHAR * 0.8)

char words[NUM_WORDS][WORD_LENGTH + 1];
int index = 0;

void generate_words(void);
void print_word(void);

int main(void) {
    clock_t start, end;
    double elapsed_time;

    generate_words();

    start = clock();

    while (1) {
        print_word();
        printf(" Press Enter to continue...\n");
        getchar();
        system("clear"); // For Linux
        // system("cls");  // For Windows
    }

    end = clock();
    elapsed_time = (double)(end - start) / CLOCKS_PER_SEC;
    printf("\nTotal time elapsed: %.2f seconds.\n", elapsed_time);
    return 0;
}

void generate_words(void) {
    FILE *file = fopen("words.txt", "r");
    int i = 0;

    if (file != NULL) {
        while (fscanf(file, "%s", words[i]) != EOF) {
            i++;
        }
        fclose(file);
    }
}

void print_word(void) {
    int rand_index = rand() % index;
    printf("%s\n", words[rand_index]);
}