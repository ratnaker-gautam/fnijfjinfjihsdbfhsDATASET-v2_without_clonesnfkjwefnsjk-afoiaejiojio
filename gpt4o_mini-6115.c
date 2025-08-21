//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_PARTICIPANTS 100

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
    char email[MAX_NAME_LEN];
} Participant;

typedef struct {
    Participant *participants;
    int count;
    int capacity;
} Event;

// Function to initialize the event
Event* create_event(int capacity) {
    Event *event = (Event*)malloc(sizeof(Event));
    if (!event) {
        fprintf(stderr, "Memory allocation for Event failed!\n");
        exit(1);
    }
    event->participants = (Participant*)malloc(sizeof(Participant) * capacity);
    if (!event->participants) {
        free(event);
        fprintf(stderr, "Memory allocation for Participants failed!\n");
        exit(1);
    }
    event->count = 0;
    event->capacity = capacity;
    return event;
}

// Function to add a participant to the event
void add_participant(Event *event, const char *name, int age, const char *email) {
    if (event->count >= event->capacity) {
        event->capacity *= 2; // Double the capacity
        event->participants = (Participant*)realloc(event->participants, sizeof(Participant) * event->capacity);
        if (!event->participants) {
            fprintf(stderr, "Memory reallocation for Participants failed!\n");
            exit(1);
        }
    }
    strncpy(event->participants[event->count].name, name, MAX_NAME_LEN);
    event->participants[event->count].age = age;
    strncpy(event->participants[event->count].email, email, MAX_NAME_LEN);
    event->count++;
}

// Function to display participants
void display_participants(const Event *event) {
    printf("Participants List:\n");
    for (int i = 0; i < event->count; i++) {
        printf("Name: %s, Age: %d, Email: %s\n", 
               event->participants[i].name, 
               event->participants[i].age, 
               event->participants[i].email);
    }
}

// Function to free memory
void free_event(Event *event) {
    free(event->participants);
    free(event);
}

// Main function
int main() {
    int initial_capacity = 5;
    Event *event = create_event(initial_capacity);

    // Sample participant entries
    add_participant(event, "Alice Johnson", 28, "alice@example.com");
    add_participant(event, "Bob Smith", 35, "bob@example.com");
    add_participant(event, "Charlie Brown", 22, "charlie@example.com");
    add_participant(event, "Daisy Ridley", 30, "daisy@example.com");
    add_participant(event, "Edward Norton", 45, "edward@example.com");
    
    // Display participants
    display_participants(event);

    // Add more participants to demonstrate dynamic resizing
    add_participant(event, "Fiona Apple", 26, "fiona@example.com");
    add_participant(event, "George Clooney", 60, "george@example.com");
    
    printf("\nAfter adding more participants:\n");
    display_participants(event);

    // Clean up memory
    free_event(event);
    
    return 0;
}