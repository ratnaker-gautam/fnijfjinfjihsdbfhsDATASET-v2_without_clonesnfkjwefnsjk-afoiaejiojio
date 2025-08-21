//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 100

struct node {
    char data[MAX_SIZE];
    struct node* next;
};

struct node* head = NULL;

void push(char* data) {
    struct node* new_node = (struct node*)malloc(sizeof(struct node));
    strcpy(new_node->data, data);
    new_node->next = head;
    head = new_node;
}

void pop() {
    if(head == NULL) {
        printf("Stack is empty.\n");
        return;
    }
    struct node* temp = head;
    head = head->next;
    free(temp);
}

void display() {
    if(head == NULL) {
        printf("Stack is empty.\n");
        return;
    }
    printf("Stack: ");
    struct node* temp = head;
    while(temp!= NULL) {
        printf("%s ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    char choice;
    do {
        printf("Enter your choice:\n");
        printf("1. Push\n");
        printf("2. Pop\n");
        printf("3. Display\n");
        printf("4. Exit\n");
        scanf("%c", &choice);
        switch(choice) {
            case '1':
                char data[MAX_SIZE];
                printf("Enter data to push: ");
                scanf("%s", data);
                push(data);
                break;
            case '2':
                pop();
                break;
            case '3':
                display();
                break;
            case '4':
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while(choice!= '4');
    return 0;
}