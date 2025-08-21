//Falcon-180B DATASET v1.0 Category: System event logger ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_NUM 1000
#define MAX_EVENT_LENGTH 1024

// Event struct
typedef struct {
    char event_type[32];
    char event_message[1024];
    time_t event_time;
} Event;

// Linked List Node
typedef struct node {
    Event data;
    struct node* next;
} Node;

// Linked List
Node* head = NULL;

// Function to add an event to the linked list
void add_event(char* event_type, char* event_message) {
    Event new_event;
    strcpy(new_event.event_type, event_type);
    strcpy(new_event.event_message, event_message);
    new_event.event_time = time(NULL);
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->data = new_event;
    new_node->next = NULL;
    if (head == NULL) {
        head = new_node;
    }
    else {
        Node* temp = head;
        while (temp->next!= NULL) {
            temp = temp->next;
        }
        temp->next = new_node;
    }
}

// Function to print all events in the linked list
void print_events() {
    Node* temp = head;
    while (temp!= NULL) {
        printf("Event Type: %s\n", temp->data.event_type);
        printf("Event Message: %s\n", temp->data.event_message);
        printf("Event Time: %s\n\n", ctime(&temp->data.event_time));
        temp = temp->next;
    }
}

// Main function
int main() {
    add_event("Information", "Program started");
    add_event("Warning", "Memory usage high");
    add_event("Error", "File not found");
    print_events();
    return 0;
}