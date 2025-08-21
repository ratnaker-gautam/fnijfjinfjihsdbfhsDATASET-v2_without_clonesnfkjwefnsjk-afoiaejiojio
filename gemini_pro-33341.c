//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    int age;
    char *address;
    char *phone;
} person;

typedef struct {
    char *name;
    char *description;
    person *members;
    int num_members;
} group;

int main() {
    // Create a database of people
    person people[] = {
        {"John", 30, "123 Main Street", "555-1212"},
        {"Mary", 25, "456 Elm Street", "555-1213"},
        {"Bob", 40, "789 Oak Street", "555-1214"},
        {"Alice", 35, "1011 Pine Street", "555-1215"},
        {"Tom", 28, "1213 Maple Street", "555-1216"}
    };
    int num_people = sizeof(people) / sizeof(person);

    // Create a database of groups
    group groups[] = {
        {"Friends", "A group of friends", people, num_people},
        {"Family", "A group of family members", people, num_people},
        {"Work", "A group of work colleagues", people, num_people}
    };
    int num_groups = sizeof(groups) / sizeof(group);

    // Print the database
    printf("People:\n");
    for (int i = 0; i < num_people; i++) {
        printf("Name: %s\n", people[i].name);
        printf("Age: %d\n", people[i].age);
        printf("Address: %s\n", people[i].address);
        printf("Phone: %s\n\n", people[i].phone);
    }

    printf("Groups:\n");
    for (int i = 0; i < num_groups; i++) {
        printf("Name: %s\n", groups[i].name);
        printf("Description: %s\n", groups[i].description);
        printf("Members:\n");
        for (int j = 0; j < groups[i].num_members; j++) {
            printf(" - %s\n", groups[i].members[j].name);
        }
        printf("\n");
    }

    return 0;
}