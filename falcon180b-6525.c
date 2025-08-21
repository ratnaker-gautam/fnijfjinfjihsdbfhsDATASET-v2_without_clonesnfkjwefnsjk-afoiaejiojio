//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 100

struct node {
    char name[MAX_SIZE];
    char email[MAX_SIZE];
    struct node* next;
};

void addNode(struct node** head, char* name, char* email) {
    struct node* newNode = (struct node*)malloc(sizeof(struct node));
    strcpy(newNode->name, name);
    strcpy(newNode->email, email);
    newNode->next = *head;
    *head = newNode;
}

void printList(struct node* head) {
    while (head!= NULL) {
        printf("Name: %s\nEmail: %s\n", head->name, head->email);
        head = head->next;
    }
}

int main() {
    struct node* head = NULL;
    char choice;
    do {
        printf("1. Add a new subscriber\n2. Print mailing list\n3. Exit\n");
        scanf("%c", &choice);
        switch (choice) {
            case '1':
                char name[MAX_SIZE], email[MAX_SIZE];
                printf("Enter name: ");
                scanf("%s", name);
                printf("Enter email: ");
                scanf("%s", email);
                addNode(&head, name, email);
                break;
            case '2':
                printf("Mailing list:\n");
                printList(head);
                break;
            case '3':
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice!= '3');
    return 0;
}