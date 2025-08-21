//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1000
#define MAX_BOOK_SIZE 100000

typedef struct {
    char title[MAX_LINE_SIZE];
    char author[MAX_LINE_SIZE];
    char genre[MAX_LINE_SIZE];
    char description[MAX_LINE_SIZE];
} Book;

typedef struct {
    Book book;
    char text[MAX_BOOK_SIZE];
} Ebook;

void read_ebook(FILE *ebook_file, Ebook *ebook) {
    char line[MAX_LINE_SIZE];
    int line_count = 0;
    while (fgets(line, MAX_LINE_SIZE, ebook_file)!= NULL) {
        if (line_count == 0) {
            strcpy(ebook->book.title, line);
        } else if (line_count == 1) {
            strcpy(ebook->book.author, line);
        } else if (line_count == 2) {
            strcpy(ebook->book.genre, line);
        } else if (line_count == 3) {
            strcpy(ebook->book.description, line);
        } else {
            strcat(ebook->text, line);
            strcat(ebook->text, "\n");
        }
        line_count++;
    }
}

void display_ebook(Ebook *ebook) {
    printf("Title: %s\n", ebook->book.title);
    printf("Author: %s\n", ebook->book.author);
    printf("Genre: %s\n", ebook->book.genre);
    printf("Description: %s\n", ebook->book.description);
    printf("Text:\n%s", ebook->text);
}

int main() {
    Ebook ebook;
    FILE *ebook_file = fopen("example.ebook", "r");
    if (ebook_file == NULL) {
        printf("Error: ebook file not found.\n");
        return 1;
    }
    read_ebook(ebook_file, &ebook);
    fclose(ebook_file);
    display_ebook(&ebook);
    return 0;
}