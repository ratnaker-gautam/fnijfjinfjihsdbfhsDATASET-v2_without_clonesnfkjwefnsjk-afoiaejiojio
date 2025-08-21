//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOK_SIZE 1000000
#define MAX_BOOK_NAME_LEN 100
#define MAX_LINE_LEN 1000

typedef struct {
    char name[MAX_BOOK_NAME_LEN];
    char text[MAX_BOOK_SIZE];
    int num_lines;
} Book;

void read_book(Book* book, FILE* fp) {
    char line[MAX_LINE_LEN];
    book->num_lines = 0;

    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        strcat(book->text, line);
        book->num_lines++;
    }
}

void print_book(Book* book, int start_line, int num_lines) {
    char* text = book->text;
    int len = strlen(text);

    if (start_line < 0) {
        start_line = 0;
    } else if (start_line > book->num_lines - 1) {
        start_line = book->num_lines - 1;
    }

    if (num_lines > book->num_lines - start_line) {
        num_lines = book->num_lines - start_line;
    }

    printf("Book: %s\n", book->name);
    printf("Starting at line %d:\n", start_line + 1);
    for (int i = 0; i < num_lines; i++) {
        printf("%s", &text[start_line * MAX_LINE_LEN + i * MAX_LINE_LEN]);
    }
}

int main() {
    Book book1 = {"The Great Gatsby", ""};
    read_book(&book1, "great_gatsby.txt");

    Book book2 = {"To Kill a Mockingbird", ""};
    read_book(&book2, "to_kill_a_mockingbird.txt");

    int choice;
    printf("Choose a book:\n1. The Great Gatsby\n2. To Kill a Mockingbird\n");
    scanf("%d", &choice);

    int start_line, num_lines;
    printf("Enter starting line: ");
    scanf("%d", &start_line);
    printf("Enter number of lines: ");
    scanf("%d", &num_lines);

    switch (choice) {
        case 1:
            print_book(&book1, start_line, num_lines);
            break;
        case 2:
            print_book(&book2, start_line, num_lines);
            break;
        default:
            printf("Invalid choice.\n");
            break;
    }

    return 0;
}