//Falcon2-11B DATASET v1.0 Category: Ebook reader ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char title[50];
    char author[50];
    char publisher[50];
    char year[5];
} Ebook;

void display_ebook(Ebook* book);
void update_ebook_title(Ebook* book, const char* new_title);
void update_ebook_author(Ebook* book, const char* new_author);
void update_ebook_publisher(Ebook* book, const char* new_publisher);
void update_ebook_year(Ebook* book, const char* new_year);

int main() {
    Ebook my_ebook = {"The Great Gatsby", "F. Scott Fitzgerald", "Scribner", "1925"};

    display_ebook(&my_ebook);

    update_ebook_title(&my_ebook, "The Catcher in the Rye");
    display_ebook(&my_ebook);

    update_ebook_author(&my_ebook, "J. D. Salinger");
    display_ebook(&my_ebook);

    update_ebook_publisher(&my_ebook, "Little, Brown and Company");
    display_ebook(&my_ebook);

    update_ebook_year(&my_ebook, "1951");
    display_ebook(&my_ebook);

    return 0;
}

void display_ebook(Ebook* book) {
    printf("Title: %s\n", book->title);
    printf("Author: %s\n", book->author);
    printf("Publisher: %s\n", book->publisher);
    printf("Year: %s\n", book->year);
}

void update_ebook_title(Ebook* book, const char* new_title) {
    strcpy(book->title, new_title);
}

void update_ebook_author(Ebook* book, const char* new_author) {
    strcpy(book->author, new_author);
}

void update_ebook_publisher(Ebook* book, const char* new_publisher) {
    strcpy(book->publisher, new_publisher);
}

void update_ebook_year(Ebook* book, const char* new_year) {
    strcpy(book->year, new_year);
}