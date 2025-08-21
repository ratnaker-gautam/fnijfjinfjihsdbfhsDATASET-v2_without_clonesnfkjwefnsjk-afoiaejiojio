//LLAMA2-13B DATASET v1.0 Category: Database querying ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 50
#define MAX_AGE 100

struct person {
    char name[MAX_NAME_LEN];
    int age;
};

void query_database(struct person* people, int num_people) {
    int i, j, k;
    char search_term[50];

    // Initialize search term to empty string
    memset(search_term, 0, sizeof(search_term));

    // Ask user for search term
    printf("What do you want to search for? ");
    fgets(search_term, sizeof(search_term), stdin);

    // Loop through database and print matching records
    for (i = 0; i < num_people; i++) {
        struct person* p = people + i;

        // Check if search term is empty
        if (strlen(search_term) == 0) {
            printf("%d. %s (%d years old)\n", i + 1, p->name, p->age);
        } else {
            // Check if name contains search term
            if (strstr(p->name, search_term) != NULL) {
                printf("%d. %s (%d years old)\n", i + 1, p->name, p->age);
            }
        }
    }
}

int main() {
    struct person people[] = {
        {"Alice", 25},
        {"Bob", 30},
        {"Charlie", 35},
        {"David", 40},
        {"Eve", 20},
    };
    int num_people = sizeof(people) / sizeof(people[0]);

    query_database(people, num_people);

    return 0;
}