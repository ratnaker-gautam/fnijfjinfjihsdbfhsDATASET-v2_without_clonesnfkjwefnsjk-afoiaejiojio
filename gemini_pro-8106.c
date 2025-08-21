//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[32];
    int age;
    char address[64];
    char phone[16];
} Person;

typedef struct {
    int id;
    char name[32];
    int num_people;
    Person people[10];
} Family;

int main() {
    Family family1 = {
        .id = 1,
        .name = "Smith",
        .num_people = 4,
        .people = {
            { .name = "John", .age = 45, .address = "123 Main Street", .phone = "555-1212" },
            { .name = "Jane", .age = 42, .address = "123 Main Street", .phone = "555-1213" },
            { .name = "Jack", .age = 16, .address = "123 Main Street", .phone = "555-1214" },
            { .name = "Jill", .age = 14, .address = "123 Main Street", .phone = "555-1215" },
        },
    };

    Family family2 = {
        .id = 2,
        .name = "Jones",
        .num_people = 3,
        .people = {
            { .name = "Tom", .age = 48, .address = "456 Elm Street", .phone = "555-2323" },
            { .name = "Mary", .age = 46, .address = "456 Elm Street", .phone = "555-2324" },
            { .name = "Bob", .age = 18, .address = "456 Elm Street", .phone = "555-2325" },
        },
    };

    // Print the information for each family.
    printf("Family 1:\n");
    printf("  ID: %d\n", family1.id);
    printf("  Name: %s\n", family1.name);
    printf("  Number of people: %d\n", family1.num_people);
    for (int i = 0; i < family1.num_people; i++) {
        printf("    Person %d:\n", i + 1);
        printf("      Name: %s\n", family1.people[i].name);
        printf("      Age: %d\n", family1.people[i].age);
        printf("      Address: %s\n", family1.people[i].address);
        printf("      Phone: %s\n", family1.people[i].phone);
    }

    printf("\nFamily 2:\n");
    printf("  ID: %d\n", family2.id);
    printf("  Name: %s\n", family2.name);
    printf("  Number of people: %d\n", family2.num_people);
    for (int i = 0; i < family2.num_people; i++) {
        printf("    Person %d:\n", i + 1);
        printf("      Name: %s\n", family2.people[i].name);
        printf("      Age: %d\n", family2.people[i].age);
        printf("      Address: %s\n", family2.people[i].address);
        printf("      Phone: %s\n", family2.people[i].phone);
    }

    return 0;
}