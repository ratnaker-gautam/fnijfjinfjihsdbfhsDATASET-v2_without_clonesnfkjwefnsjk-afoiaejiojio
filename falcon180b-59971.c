//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define structure for our knights
typedef struct {
    char name[50];
    int age;
    int strength;
} Knight;

// Function to add a knight to the database
void add_knight(Knight* knights, int count, char* name, int age, int strength) {
    strcpy(knights[count].name, name);
    knights[count].age = age;
    knights[count].strength = strength;
}

// Function to print all knights in the database
void print_knights(Knight* knights, int count) {
    printf("Knights in the Database:\n");
    for (int i = 0; i < count; i++) {
        printf("Name: %s\nAge: %d\nStrength: %d\n\n", knights[i].name, knights[i].age, knights[i].strength);
    }
}

// Function to search for a knight by name
int search_knight(Knight* knights, int count, char* name) {
    for (int i = 0; i < count; i++) {
        if (strcmp(knights[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int main() {
    Knight knights[100];
    int count = 0;

    // Add some knights to the database
    add_knight(knights, count, "Sir Lancelot", 35, 90);
    add_knight(knights, count, "Sir Galahad", 28, 80);
    add_knight(knights, count, "Sir Percival", 42, 70);

    // Print all knights in the database
    print_knights(knights, count);

    // Search for a knight by name
    int index = search_knight(knights, count, "Sir Lancelot");
    if (index!= -1) {
        printf("Found knight: %s\n", knights[index].name);
    } else {
        printf("Knight not found.\n");
    }

    return 0;
}