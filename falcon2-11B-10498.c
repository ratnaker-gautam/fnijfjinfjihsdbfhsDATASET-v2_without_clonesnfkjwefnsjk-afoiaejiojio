//Falcon2-11B DATASET v1.0 Category: Ebook reader ; Style: random
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char *title;
    char *author;
    char *isbn;
    char *pages;
    int rating;
} ebook;

ebook ebooks[10];
int num_ebooks = 0;

int main() {
    int choice;
    int i;

    printf("Welcome to the Ebook Reader!\n");
    printf("------------------------------\n");

    while (1) {
        printf("1. Add a new ebook\n");
        printf("2. Search for an ebook\n");
        printf("3. View all ebooks\n");
        printf("4. Exit\n");
        printf("------------------------------\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_ebook();
                break;
            case 2:
                search_ebook();
                break;
            case 3:
                view_ebooks();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice!\n");
                break;
        }

        printf("Do you want to continue? (y/n): ");
        scanf(" %c", &i);
    }

    return 0;
}

void add_ebook() {
    int i;
    char title[100], author[100], isbn[20], pages[10];
    float rating;

    printf("Enter the title of the ebook: ");
    fgets(title, 100, stdin);
    title[strcspn(title, "\n")] = '\0';

    printf("Enter the author of the ebook: ");
    fgets(author, 100, stdin);
    author[strcspn(author, "\n")] = '\0';

    printf("Enter the ISBN of the ebook: ");
    fgets(isbn, 20, stdin);
    isbn[strcspn(isbn, "\n")] = '\0';

    printf("Enter the number of pages: ");
    fgets(pages, 10, stdin);
    pages[strcspn(pages, "\n")] = '\0';

    printf("Enter the rating of the ebook (out of 5): ");
    scanf("%f", &rating);

    ebooks[num_ebooks].title = title;
    ebooks[num_ebooks].author = author;
    ebooks[num_ebooks].isbn = isbn;
    ebooks[num_ebooks].pages = pages;
    ebooks[num_ebooks].rating = rating;

    num_ebooks++;
}

void search_ebook() {
    int i;
    char title[100], author[100], isbn[20], pages[10];
    int found = 0;

    printf("Enter the title of the ebook: ");
    fgets(title, 100, stdin);
    title[strcspn(title, "\n")] = '\0';

    printf("Enter the author of the ebook: ");
    fgets(author, 100, stdin);
    author[strcspn(author, "\n")] = '\0';

    printf("Enter the ISBN of the ebook: ");
    fgets(isbn, 20, stdin);
    isbn[strcspn(isbn, "\n")] = '\0';

    printf("Enter the number of pages: ");
    fgets(pages, 10, stdin);
    pages[strcspn(pages, "\n")] = '\0';

    for (i = 0; i < num_ebooks; i++) {
        if (strcmp(ebooks[i].title, title) == 0 &&
            strcmp(ebooks[i].author, author) == 0 &&
            strcmp(ebooks[i].isbn, isbn) == 0 &&
            strcmp(ebooks[i].pages, pages) == 0) {
            found = 1;
            printf("Ebook found!\n");
            printf("Title: %s\n", ebooks[i].title);
            printf("Author: %s\n", ebooks[i].author);
            printf("ISBN: %s\n", ebooks[i].isbn);
            printf("Pages: %s\n", ebooks[i].pages);
            printf("Rating: %d/%d\n", ebooks[i].rating, 5);
            break;
        }
    }

    if (found == 0) {
        printf("Ebook not found!\n");
    }
}

void view_ebooks() {
    int i;

    printf("Title\tAuthor\tISBN\tPages\tRating\n");
    printf("-----------------------------------\n");

    for (i = 0; i < num_ebooks; i++) {
        printf("%s\t%s\t%s\t%s\t%d/%d\n", ebooks[i].title, ebooks[i].author, ebooks[i].isbn, ebooks[i].pages, ebooks[i].rating, 5);
    }
}