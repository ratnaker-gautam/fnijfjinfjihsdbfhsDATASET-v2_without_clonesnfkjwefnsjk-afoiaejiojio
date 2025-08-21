//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAX_LINES 1000
#define MAX_LINE_LENGTH 1000

typedef struct {
    char *line;
    int line_length;
} Line;

typedef struct {
    Line *lines;
    int num_lines;
} Book;

void *read_file(void *arg) {
    Book *book = arg;
    FILE *fp = fopen("example.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    int line_num = 0;
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        if (line_num >= MAX_LINES) {
            printf("Error: file too long\n");
            exit(1);
        }
        book->lines[line_num].line = strdup(line);
        book->lines[line_num].line_length = strlen(line);
        line_num++;
    }

    fclose(fp);
    book->num_lines = line_num;
    return NULL;
}

void display_lines(Book *book) {
    for (int i = 0; i < book->num_lines; i++) {
        printf("%s\n", book->lines[i].line);
    }
}

int main() {
    Book book;
    book.lines = malloc(MAX_LINES * sizeof(Line));
    book.num_lines = 0;

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, read_file, &book);

    pthread_join(thread_id, NULL);

    display_lines(&book);

    for (int i = 0; i < book.num_lines; i++) {
        free(book.lines[i].line);
    }
    free(book.lines);

    return 0;
}