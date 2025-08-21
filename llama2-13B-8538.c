//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>

#define BUFFER_SIZE 4096
#define BOOK_NAME "The Great Gatsby"
#define AUTHOR "F. Scott Fitzgerald"

typedef struct {
    char *name;
    char *author;
    char *text;
} Book;

Book current_book;

void init_book(void) {
    current_book.name = BOOK_NAME;
    current_book.author = AUTHOR;
    current_book.text = malloc(BUFFER_SIZE);
}

void read_book(void) {
    int fd = open(current_book.name, O_RDONLY);
    if (fd == -1) {
        perror("Failed to open book");
        return;
    }

    char buffer[BUFFER_SIZE];
    size_t bytes_read = read(fd, buffer, BUFFER_SIZE);
    if (bytes_read == -1) {
        perror("Failed to read from book");
        close(fd);
        return;
    }

    current_book.text = realloc(current_book.text, bytes_read + 1);
    strcpy(current_book.text, buffer);

    close(fd);
}

void display_book(void) {
    printf("Book: %s\n", current_book.name);
    printf("Author: %s\n", current_book.author);
    printf("%s\n", current_book.text);
}

int main(void) {
    init_book();

    while (1) {
        read_book();
        display_book();
    }

    return 0;
}