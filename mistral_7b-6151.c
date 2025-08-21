//MISTRAL-7B DATASET v1.0 Category: Ebook reader ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 100
#define PAGE_WIDTH 80
#define PAGE_HEIGHT 25
#define MARGIN 5

typedef struct {
    int x, y;
} position;

typedef struct {
    char *filename;
    position start;
    position current;
} book;

bool is_inside(position pos, int width, int height) {
    return pos.x >= 0 && pos.x < width && pos.y >= 0 && pos.y < height;
}

void print_position(position pos) {
    printf("(%d, %d)", pos.x, pos.y);
}

void print_char(char c, position pos) {
    if (!is_inside(pos, PAGE_WIDTH, PAGE_HEIGHT)) return;

    printf("%c", c);
    pos.x++;

    if (pos.x >= PAGE_WIDTH) {
        pos.x = 0;
        pos.y++;

        if (pos.y >= PAGE_HEIGHT) {
            printf("\nNew page:\n");
            pos.y = 0;
            pos.x = MARGIN;
        }
    }
}

void print_line(char *line, position pos) {
    int len = strlen(line);
    position current = pos;

    for (int i = 0; i < len; i++) {
        print_char(line[i], current);
    }

    current.x = 0;
}

void read_book(book *book) {
    FILE *file = fopen(book->filename, "r");

    if (file == NULL) {
        printf("Error: Could not open file %s\n", book->filename);
        return;
    }

    char line[MAX_LINE_LENGTH];
    position pos = book->start;

    while (fgets(line, MAX_LINE_LENGTH, file)) {
        print_line(line, pos);
    }

    fclose(file);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <book_filename>\n", argv[0]);
        return 1;
    }

    book my_book = {
        .filename = argv[1],
        .start = {.x = MARGIN, .y = MARGIN},
        .current = {.x = MARGIN, .y = MARGIN}
    };

    read_book(&my_book);

    return 0;
}