//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: sophisticated
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_BOOKS 100

typedef struct book {
    char title[50];
    char author[50];
    int quantity;
    struct book* next;
} book;

book* insertBook(book* head) {
    book* newBook = (book*)malloc(sizeof(book));
    printf("Enter book title: ");
    scanf("%s", newBook->title);
    printf("Enter book author: ");
    scanf("%s", newBook->author);
    printf("Enter book quantity: ");
    scanf("%d", &newBook->quantity);
    newBook->next = NULL;

    if (head == NULL) {
        head = newBook;
    } else {
        book* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newBook;
    }

    return head;
}

void searchBook(book* head) {
    char title[50];
    printf("Enter book title: ");
    scanf("%s", title);

    book* temp = head;
    while (temp) {
        if (strcmp(temp->title, title) == 0) {
            printf("Book title: %s\n", temp->title);
            printf("Book author: %s\n", temp->author);
            printf("Book quantity: %d\n", temp->quantity);
            break;
        }
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Book not found.\n");
    }
}

void deleteBook(book* head) {
    char title[50];
    printf("Enter book title: ");
    scanf("%s", title);

    book* temp = head;
    book* prev = NULL;

    while (temp) {
        if (strcmp(temp->title, title) == 0) {
            if (prev) {
                prev->next = temp->next;
            } else {
                head = temp->next;
            }
            free(temp);
            break;
        }
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Book not found.\n");
    }
}

int main() {
    book* head = NULL;

    while (1) {
        printf("1. Insert Book\n");
        printf("2. Search Book\n");
        printf("3. Delete Book\n");
        printf("Enter your choice: ");

        int choice = scanf("%d");

        switch (choice) {
            case 1:
                insertBook(head);
                break;
            case 2:
                searchBook(head);
                break;
            case 3:
                deleteBook(head);
                break;
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}