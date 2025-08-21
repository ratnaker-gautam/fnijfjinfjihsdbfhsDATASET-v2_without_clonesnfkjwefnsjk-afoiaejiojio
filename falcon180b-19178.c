//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOK_SIZE 1000000
#define WORD_DELIMITER " "

typedef struct {
    char title[100];
    char author[100];
    char content[MAX_BOOK_SIZE];
} EBook;

int read_ebook(EBook* ebook, FILE* fp) {
    char line[200];
    char* token;

    fseek(fp, 0, SEEK_SET);
    fgets(line, sizeof(line), fp); // read the first line (title)
    strcpy(ebook->title, line);

    while (fgets(line, sizeof(line), fp)) { // read the rest of the lines (author and content)
        token = strtok(line, WORD_DELIMITER);
        if (token == NULL)
            break;
        strcpy(ebook->author, token);

        while (fgets(line, sizeof(line), fp)) { // read the content
            strcat(ebook->content, line);
        }
    }

    return 1;
}

int main() {
    EBook ebook;
    FILE* fp;

    fp = fopen("example.ebook", "r");
    if (fp == NULL) {
        printf("Error opening ebook file.\n");
        exit(1);
    }

    if (read_ebook(&ebook, fp) == 0) {
        printf("Error reading ebook data.\n");
        exit(1);
    }

    printf("Title: %s\n", ebook.title);
    printf("Author: %s\n", ebook.author);
    printf("Content:\n%s", ebook.content);

    fclose(fp);
    return 0;
}