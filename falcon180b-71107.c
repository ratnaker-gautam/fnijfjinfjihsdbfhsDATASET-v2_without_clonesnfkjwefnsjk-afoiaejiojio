//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_COLUMNS 1000
#define DELIMITER ','

typedef struct {
    char *name;
    int age;
    char *gender;
} Person;

int read_csv_file(const char *filename, Person **people, int *num_people) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", filename);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    Person *data = NULL;
    int num_columns = 0;
    int row = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *token = strtok(line, DELIMITER);
        if (token == NULL) {
            printf("Error parsing line: %d\n", row+1);
            fclose(file);
            return 1;
        }

        if (row == 0) {
            // Header row, determine number of columns
            while ((token = strtok(NULL, DELIMITER))!= NULL) {
                num_columns++;
            }
        } else {
            // Data row, allocate memory for new person
            data = realloc(data, sizeof(Person) * (row+1));

            Person *person = &data[row];
            person->name = strdup(token);

            token = strtok(NULL, DELIMITER);
            person->age = atoi(token);

            token = strtok(NULL, DELIMITER);
            person->gender = strdup(token);

            row++;
        }
    }

    fclose(file);

    *people = data;
    *num_people = row;

    return 0;
}

void print_people(Person *people, int num_people) {
    for (int i = 0; i < num_people; i++) {
        printf("Name: %s\n", people[i].name);
        printf("Age: %d\n", people[i].age);
        printf("Gender: %s\n\n", people[i].gender);
    }
}

int main() {
    Person *people = NULL;
    int num_people = 0;

    if (read_csv_file("data.csv", &people, &num_people)!= 0) {
        return 1;
    }

    print_people(people, num_people);

    for (int i = 0; i < num_people; i++) {
        free(people[i].name);
        free(people[i].gender);
        free(people[i].name);
    }
    free(people);

    return 0;
}