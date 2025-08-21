//Falcon-180B DATASET v1.0 Category: Database querying ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_QUERY_LEN 1000

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
} Person;

typedef struct {
    char query[MAX_QUERY_LEN];
    int (*fn)(void*, char*);
} Query;

int query_age(void* data, char* result) {
    Person* person = (Person*)data;
    sprintf(result, "%d", person->age);
    return 0;
}

int main() {
    Person people[] = {{"Alice", 25}, {"Bob", 30}, {"Charlie", 35}};
    int num_people = sizeof(people)/sizeof(people[0]);

    Query queries[] = {{"SELECT name, age FROM people WHERE age >?", query_age}, {"SELECT name, age FROM people", NULL}};
    int num_queries = sizeof(queries)/sizeof(queries[0]);

    for (int i = 0; i < num_queries; i++) {
        if (queries[i].fn!= NULL) {
            char result[MAX_QUERY_LEN];
            void* data = &people[0];
            int j;
            for (j = 1; j < num_people; j++) {
                if (atoi(queries[i].query+strlen(queries[i].query)-1) <= people[j].age) {
                    data = &people[j];
                    break;
                }
            }
            queries[i].fn(data, result);
            printf("%s\n", result);
        } else {
            printf("%s\n", queries[i].query);
        }
    }

    return 0;
}