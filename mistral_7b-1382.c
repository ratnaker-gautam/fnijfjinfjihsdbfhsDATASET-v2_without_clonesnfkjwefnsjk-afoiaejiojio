//MISTRAL-7B DATASET v1.0 Category: Building a CSV Reader ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLUMNS 10
#define MAX_LINE_LENGTH 1024

typedef struct {
    char name[MAX_LINE_LENGTH];
    int age;
} Person;

void parse_line(char *line, Person *person) {
    char *token[MAX_COLUMNS];
    char *delimiter = ",";
    int column_count = 0;

    person->age = 0;

    token[column_count] = strtok(line, delimiter);
    while (token[column_count] != NULL) {
        column_count++;

        if (column_count > 1) {
            if (strcmp(token[column_count - 1], "age") == 0) {
                person->age = atoi(token[column_count]);
            } else {
                strcpy(person->name, token[column_count - 1]);
            }
        }

        token[column_count] = strtok(NULL, delimiter);
    }
}

int main() {
    FILE *file = fopen("data.csv", "r");
    Person person;
    char line[MAX_LINE_LENGTH];

    if (file == NULL) {
        printf("Could not open file\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        parse_line(line, &person);
        printf("Name: %s, Age: %d\n", person.name, person.age);
    }

    fclose(file);

    return 0;
}