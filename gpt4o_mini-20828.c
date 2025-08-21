//GPT-4o-mini DATASET v1.0 Category: Data structures visualization ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    char date[20];
} RomanticDate;

typedef struct Node {
    RomanticDate date;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} DateList;

// Function to create a new romantic date
RomanticDate createRomanticDate(const char *name, const char *date) {
    RomanticDate rd;
    strncpy(rd.name, name, sizeof(rd.name));
    strncpy(rd.date, date, sizeof(rd.date));
    return rd;
}

// Function to create a new node
Node* createNode(RomanticDate date) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->date = date;
    newNode->next = NULL;
    return newNode;
}

// Function to initialize the date list
void initializeDateList(DateList* list) {
    list->head = NULL;
}

// Function to add a romantic date to the list
void addRomanticDate(DateList* list, RomanticDate date) {
    Node* newNode = createNode(date);
    if (list->head == NULL) {
        list->head = newNode;
    } else {
        Node* temp = list->head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

// Function to display the romantic dates
void displayRomanticDates(DateList* list) {
    Node* temp = list->head;
    printf("List of Romantic Dates:\n");
    while (temp != NULL) {
        printf("Date: %s, Occasion: %s\n", temp->date.date, temp->date.name);
        temp = temp->next;
    }
}

// Function to free the list
void freeDateList(DateList* list) {
    Node* current = list->head;
    Node* nextNode;
    while (current != NULL) {
        nextNode = current->next;
        free(current);
        current = nextNode;
    }
    list->head = NULL;
}

// Function to romantically connect two hearts
void celebrateLove(const char *name1, const char *name2) {
    printf("Celebrating love between %s and %s!\n", name1, name2);
}

// Function to organize a romantic evening
void organizeRomanticEvening(DateList* list) {
    printf("\nOrganizing a Romantic Evening...\n");
    displayRomanticDates(list);
    celebrateLove("Alice", "Bob");
}

int main() {
    DateList romanticDates;
    initializeDateList(&romanticDates);

    RomanticDate rd1 = createRomanticDate("First Date", "2023-02-14");
    RomanticDate rd2 = createRomanticDate("Wedding Anniversary", "2023-06-20");
    RomanticDate rd3 = createRomanticDate("Valentine's Day", "2023-02-14");

    addRomanticDate(&romanticDates, rd1);
    addRomanticDate(&romanticDates, rd2);
    addRomanticDate(&romanticDates, rd3);

    organizeRomanticEvening(&romanticDates);

    // Free memory before ending the program
    freeDateList(&romanticDates);

    return 0;
}