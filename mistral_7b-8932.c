//MISTRAL-7B DATASET v1.0 Category: Ebook reader ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define MAX_BOOK_SIZE 1024 * 1024 // 1MB
#define BUFFER_SIZE 8192

typedef struct {
    char *title;
    char *author;
    char *content;
    int size;
    int page;
} Book;

void read_book(const char *path) {
    int fd = open(path, O_RDONLY);
    if (fd < 0) {
        printf("Error: Can't open the book file!\n");
        return;
    }

    char buffer[BUFFER_SIZE];
    Book my_book;
    my_book.size = 0;

    while (read(fd, buffer, BUFFER_SIZE) > 0) {
        if (my_book.size + strlen(buffer) >= MAX_BOOK_SIZE) {
            printf("Warning: Book size limit reached!\n");
            break;
        }
        strcat(my_book.content, buffer);
        my_book.size += strlen(buffer) + 1;
    }

    close(fd);

    my_book.title = strtok(my_book.content, "\n\r");
    my_book.title[strcspn(my_book.title, "\n\r")] = 0;
    my_book.author = strtok(NULL, "\n\r");
    my_book.author[strcspn(my_book.author, "\n\r")] = 0;

    printf("Title: %s\n", my_book.title);
    printf("Author: %s\n", my_book.author);
    printf("Content:\n%s\n", my_book.content);

    free(my_book.content);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <book_file>\n", argv[0]);
        return 1;
    }

    read_book(argv[1]);

    return 0;
}