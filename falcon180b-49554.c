//Falcon-180B DATASET v1.0 Category: Educational ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_SIZE 20

int main() {
    char *words[MAX_WORDS];
    int num_words = 0;
    char input[MAX_WORD_SIZE];
    char delimiter[] = ",.?!;:\"'";
    int i = 0;
    int j = 0;
    int k = 0;
    int word_size = 0;
    int word_count = 0;
    char *word_ptr = NULL;
    int *word_count_ptr = NULL;
    int *word_size_ptr = NULL;
    char *end_ptr = NULL;
    int rand_num;
    srand(time(NULL));

    // initialize the array of words
    for (i = 0; i < MAX_WORDS; i++) {
        words[i] = NULL;
    }

    // prompt the user for input
    printf("Enter a post-apocalyptic story: ");

    // read the input
    fgets(input, MAX_WORD_SIZE, stdin);

    // remove the newline character
    input[strcspn(input, "\n")] = '\0';

    // tokenize the input
    word_ptr = strtok(input, delimiter);
    while (word_ptr!= NULL) {
        word_count++;
        word_size = strlen(word_ptr);
        if (word_size > MAX_WORD_SIZE) {
            printf("Error: word is too long\n");
            exit(1);
        }
        words[num_words] = malloc(word_size + 1);
        strcpy(words[num_words], word_ptr);
        num_words++;
        word_ptr = strtok(NULL, delimiter);
    }

    // check if there are enough words
    if (num_words < 5) {
        printf("Error: not enough words\n");
        exit(1);
    }

    // display the story
    printf("In a post-apocalyptic world,\n");
    for (i = 0; i < num_words; i++) {
        printf("%s ", words[i]);
    }
    printf("\n");

    // clean up
    for (i = 0; i < num_words; i++) {
        free(words[i]);
    }

    return 0;
}