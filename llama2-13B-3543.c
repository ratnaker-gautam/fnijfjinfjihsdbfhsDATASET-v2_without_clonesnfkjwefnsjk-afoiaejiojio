//LLAMA2-13B DATASET v1.0 Category: Database querying ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_NAME_LEN 20
#define MAX_AGE 100

struct person {
    char name[MAX_NAME_LEN];
    int age;
};

// Function to query the database and print the results
void query_database(struct person *database, int num_people) {
    int i;
    for (i = 0; i < num_people; i++) {
        printf("Hello there, %s! You are %d years young.\n", database[i].name, database[i].age);
    }
}

int main() {
    // Create a database of people
    struct person database[] = {
        {"Alice", 25},
        {"Bob", 30},
        {"Charlie", 35},
        {"David", 40},
        {"Eve", 20},
        {"Frank", 45},
        {"Grace", 30},
        {"Henry", 50},
        {"Ivy", 25},
        {"Jane", 35},
        {"Kate", 40},
        {"Lily", 20},
        {"Mike", 35},
        {"Nancy", 45},
        {"Oliver", 50},
        {"Pam", 30},
        {"Quinn", 25},
        {"Rachel", 30},
        {"Sam", 40},
        {"Tina", 35},
        {"Ursula", 45},
        {"Victor", 50},
        {"Wendy", 30},
        {"Xander", 35},
        {"Yvonne", 40},
        {"Zelda", 50}
    };

    // Query the database and print the results
    query_database(database, sizeof(database) / sizeof(database[0]));

    return 0;
}