//Falcon-180B DATASET v1.0 Category: Database querying ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_NAME_LEN 64
#define MAX_QUERY_LEN 1024

struct {
    char name[MAX_NAME_LEN];
    int age;
} people[] = {
    {"Alice", 25},
    {"Bob", 30},
    {"Charlie", 20},
    {"Dave", 35},
    {"Eve", 28},
};

int num_people = sizeof(people) / sizeof(people[0]);

void print_people(int start, int end) {
    printf("Name\tAge\n");
    for (int i = start; i < end; i++) {
        printf("%s\t%d\n", people[i].name, people[i].age);
    }
}

int main() {
    char query[MAX_QUERY_LEN];
    printf("Welcome to the Cyberpunk Database.\n");
    while (true) {
        printf("Enter a query (type 'exit' to quit):\n");
        fgets(query, MAX_QUERY_LEN, stdin);
        if (strcmp(query, "exit") == 0) {
            break;
        }
        int start = 0;
        int end = num_people - 1;
        bool found_match = false;
        while (start <= end) {
            int mid = (start + end) / 2;
            if (strcmp(people[mid].name, query) == 0) {
                found_match = true;
                break;
            } else if (strcmp(people[mid].name, query) < 0) {
                start = mid + 1;
            } else {
                end = mid - 1;
            }
        }
        if (found_match) {
            printf("Found match: %s\n", people[start].name);
        } else {
            printf("No match found.\n");
        }
    }
    return 0;
}