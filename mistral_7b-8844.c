//MISTRAL-7B DATASET v1.0 Category: Banking Record System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int account_number;
    float balance;
} Customer;

typedef struct Node {
    Customer data;
    struct Node *next;
} Node;

Node *head = NULL;

void create_node(Customer data) {
    Node *new_node = (Node *) malloc(sizeof(Node));
    new_node->data = data;
    new_node->next = NULL;
    if (head == NULL) {
        head = new_node;
    } else {
        Node *temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = new_node;
    }
}

void display_customers() {
    Node *temp = head;
    printf("\n-------- BALANCE RECORDS ---------\n");
    while (temp != NULL) {
        printf("\nName: %s", temp->data.name);
        printf("\nAccount Number: %d", temp->data.account_number);
        printf("\nBalance: %.2f", temp->data.balance);
        temp = temp->next;
    }
}

void add_customer(Customer new_customer) {
    create_node(new_customer);
    printf("\nCustomer %s added successfully!\n", new_customer.name);
}

void search_customer(char *name) {
    Node *temp = head;
    int found = 0;
    while (temp != NULL && found == 0) {
        if (strcmp(temp->data.name, name) == 0) {
            printf("\nName: %s", temp->data.name);
            printf("\nAccount Number: %d", temp->data.account_number);
            printf("\nBalance: %.2f", temp->data.balance);
            found = 1;
        }
        temp = temp->next;
    }
    if (found == 0) {
        printf("\nCustomer not found!\n");
    }
}

void update_customer(char *name, float amount) {
    Node *temp = head;
    int found = 0;
    while (temp != NULL && found == 0) {
        if (strcmp(temp->data.name, name) == 0) {
            temp->data.balance += amount;
            printf("\nCustomer %s balance updated successfully with %.2f.\n", name, amount);
            found = 1;
        }
        temp = temp->next;
    }
    if (found == 0) {
        printf("\nCustomer not found!\n");
    }
}

int main() {
    Customer romeo, juliet;
    strcpy(romeo.name, "Romeo Montague");
    romeo.account_number = 1;
    romeo.balance = 5000.00;

    strcpy(juliet.name, "Juliet Capulet");
    juliet.account_number = 2;
    juliet.balance = 7000.00;

    add_customer(romeo);
    add_customer(juliet);

    display_customers();

    search_customer("Romeo Montague");
    search_customer("Mercutio");

    update_customer("Juliet Capulet", 3000.00);
    update_customer("Tybalt", 2000.00);

    display_customers();

    return 0;
}