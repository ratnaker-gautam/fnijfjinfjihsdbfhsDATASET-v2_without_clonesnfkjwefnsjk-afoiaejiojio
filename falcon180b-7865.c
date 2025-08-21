//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000 // maximum number of words in the book
#define MAX_WORD_LENGTH 50 // maximum length of a word

typedef struct {
    char *title;
    char *author;
    char *words[MAX_WORDS];
    int num_words;
} Book;

void read_book(Book *book, FILE *fp) {
    char line[100];
    char *word;

    while (fgets(line, sizeof(line), fp)!= NULL) {
        word = strtok(line, " \n\r\t");
        while (word!= NULL) {
            if (book->num_words >= MAX_WORDS) {
                break;
            }
            if (strlen(word) > MAX_WORD_LENGTH) {
                word = strtok(NULL, " \n\r\t");
                continue;
            }
            book->words[book->num_words] = strdup(word);
            book->num_words++;
            word = strtok(NULL, " \n\r\t");
        }
    }
}

int main() {
    Book book;

    FILE *fp = fopen("book.txt", "r");
    if (fp == NULL) {
        printf("Error opening book file.\n");
        exit(1);
    }

    read_book(&book, fp);
    fclose(fp);

    printf("Title: %s\n", book.title);
    printf("Author: %s\n", book.author);
    printf("Number of words: %d\n", book.num_words);

    for (int i = 0; i < book.num_words; i++) {
        printf("%s ", book.words[i]);
    }

    printf("\n");

    for (int i = 0; i < book.num_words; i++) {
        free(book.words[i]);
    }

    return 0;
}