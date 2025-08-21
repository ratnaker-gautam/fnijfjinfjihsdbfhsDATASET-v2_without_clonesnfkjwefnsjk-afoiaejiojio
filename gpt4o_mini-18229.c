//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 10
#define NAME_SIZE 50

typedef struct {
    char name[NAME_SIZE];
    int age;
} Person;

typedef struct {
    Person* people;
    int count;
} Group;

Group* create_group() {
    Group* group = (Group*)malloc(sizeof(Group));
    if (group == NULL) {
        fprintf(stderr, "Memory allocation failed for group\n");
        exit(EXIT_FAILURE);
    }

    group->people = (Person*)malloc(MAX_ENTRIES * sizeof(Person));
    if (group->people == NULL) {
        fprintf(stderr, "Memory allocation failed for people\n");
        free(group);
        exit(EXIT_FAILURE);
    }

    group->count = 0;
    return group;
}

void add_person(Group* group, const char* name, int age) {
    if (group->count >= MAX_ENTRIES) {
        fprintf(stderr, "Cannot add more people, group is full\n");
        return;
    }

    strncpy(group->people[group->count].name, name, NAME_SIZE);
    group->people[group->count].age = age;
    group->count++;
    printf("Added %s, age %d to the group.\n", name, age);
}

void display_group(const Group* group) {
    if (group->count == 0) {
        printf("The group is empty!\n");
        return;
    }
    
    printf("Group members:\n");
    for (int i = 0; i < group->count; i++) {
        printf("Name: %s, Age: %d\n", group->people[i].name, group->people[i].age);
    }
}

void free_group(Group* group) {
    if (group != NULL) {
        free(group->people);
        free(group);
        printf("Memory for group has been freed successfully.\n");
    }
}

int main() {
    Group* myGroup = create_group();

    add_person(myGroup, "Alice", 30);
    add_person(myGroup, "Bob", 25);
    add_person(myGroup, "Charlie", 35);

    display_group(myGroup);

    // Just trying to add more members than allowed
    for (int i = 0; i < 12; i++) {
        char tempName[NAME_SIZE];
        snprintf(tempName, NAME_SIZE, "Member%d", i);
        add_person(myGroup, tempName, i + 20);
    }

    display_group(myGroup);

    // Freeing up the allocated memory
    free_group(myGroup);
    
    return 0;
}