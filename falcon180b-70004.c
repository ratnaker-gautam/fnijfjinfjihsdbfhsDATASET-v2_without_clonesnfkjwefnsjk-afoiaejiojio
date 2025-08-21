//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 1000
#define MAX_WORDS 100

typedef struct {
    char *word;
    int len;
} Word;

int main() {
    char input[MAX_LEN];
    Word words[MAX_WORDS];
    int num_words = 0;
    int i, j, k;

    printf("Enter a post-apocalyptic message: ");
    fgets(input, MAX_LEN, stdin);

    // Remove leading/trailing white spaces
    input[strcspn(input, "\n")] = '\0';
    j = strlen(input) - 1;
    while (j >= 0 && isspace(input[j])) {
        input[j] = '\0';
        j--;
    }
    j++;
    strcpy(input, &input[j]);

    // Break up message into words
    char *token = strtok(input, " ");
    while (token!= NULL && num_words < MAX_WORDS) {
        words[num_words].word = token;
        words[num_words].len = strlen(token);
        num_words++;
        token = strtok(NULL, " ");
    }

    // Reverse each word
    for (i = 0; i < num_words; i++) {
        for (j = 0, k = words[i].len - 1; j < k; j++, k--) {
            char temp = words[i].word[j];
            words[i].word[j] = words[i].word[k];
            words[i].word[k] = temp;
        }
    }

    // Print reversed message
    printf("Reversed post-apocalyptic message:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s ", words[i].word);
    }
    printf("\n");

    return 0;
}