//MISTRAL-7B DATASET v1.0 Category: Time Travel Simulator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define HASH_SIZE 101

typedef struct Event {
    int timestamp;
    char description[100];
    struct Event *next;
} Event;

typedef struct HashNode {
    Event *event;
    struct HashNode *next;
} HashNode;

Event *head = NULL;
HashNode hash_table[HASH_SIZE] = {0};

void init_hash_table() {
    int i;
    for (i = 0; i < HASH_SIZE; i++) {
        hash_table[i].next = NULL;
    }
}

int hash_function(int key) {
    return key % HASH_SIZE;
}

void insert_event(int timestamp, char *description) {
    Event *new_event = (Event *)malloc(sizeof(Event));
    new_event->timestamp = timestamp;
    strcpy(new_event->description, description);
    new_event->next = NULL;

    Event *current = head;
    Event *prev = NULL;

    while (current != NULL && current->timestamp < timestamp) {
        prev = current;
        current = current->next;
    }

    if (prev == NULL) {
        head = new_event;
    } else {
        prev->next = new_event;
    }

    int index = hash_function(timestamp);
    HashNode *new_node = (HashNode *)malloc(sizeof(HashNode));
    new_node->event = new_event;
    new_node->next = hash_table[index].next;
    hash_table[index].next = new_node;
}

Event *find_event(int timestamp) {
    int index = hash_function(timestamp);
    HashNode *current = hash_table[index].next;

    while (current != NULL) {
        if (current->event->timestamp == timestamp) {
            return current->event;
        }
        current = current->next;
    }

    return NULL;
}

void travel(int timestamp) {
    Event *current = find_event(timestamp);

    if (current != NULL) {
        printf("You arrived at: %s\n", current->description);
    } else {
        printf("No event found at %d\n", timestamp);
    }
}

int main() {
    init_hash_table();

    insert_event(1955, "Birth of Elon Musk");
    insert_event(1984, "Birth of Mark Zuckerberg");
    insert_event(2004, "Founding of Facebook by Mark Zuckerberg");
    insert_event(2012, "First SpaceX Dragon spacecraft returns from ISS");
    insert_event(2018, "Elon Musk announces the Boring Company");

    travel(1984);
    travel(2012);
    travel(1955);

    return 0;
}