//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char *words[MAX_WORDS];
    int num_words;
    char text[MAX_WORD_LEN];
} EBook;

void read_ebook(EBook *ebook) {
    FILE *fp = fopen("ebook.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open ebook.txt\n");
        exit(1);
    }

    char line[MAX_WORD_LEN];
    int word_count = 0;
    while (fgets(line, MAX_WORD_LEN, fp)!= NULL) {
        char *word = strtok(line, " ");
        while (word!= NULL) {
            ebook->words[word_count] = strdup(word);
            word_count++;
            word = strtok(NULL, " ");
        }
        ebook->num_words = word_count;
    }

    fclose(fp);
}

void display_ebook(EBook *ebook) {
    for (int i = 0; i < ebook->num_words; i++) {
        printf("%s ", ebook->words[i]);
    }
    printf("\n");
}

void search_ebook(EBook *ebook, char *word) {
    for (int i = 0; i < ebook->num_words; i++) {
        if (strcmp(ebook->words[i], word) == 0) {
            printf("Found %s on line %d\n", word, i + 1);
        }
    }
}

int main() {
    EBook ebook;
    read_ebook(&ebook);
    display_ebook(&ebook);
    char search_word[MAX_WORD_LEN];
    printf("Enter a word to search for: ");
    scanf("%s", search_word);
    search_ebook(&ebook, search_word);
    return 0;
}