//MISTRAL-7B DATASET v1.0 Category: Building a CSV Reader ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define CSV_MAX_COLUMNS 100
#define CSV_MAX_LENGTH 4096
#define DELIMITER ","

typedef struct {
    char name[CSV_MAX_LENGTH];
    int age;
    float salary;
} Person;

void read_csv(FILE *file, Person *people, int *num_people) {
    char line[CSV_MAX_LENGTH];
    int num_columns = 0;
    char *token;

    *num_people = 0;

    while (fgets(line, CSV_MAX_LENGTH, file)) {
        if ((*num_people)++) {
            Person *person = &people[*num_people - 1];

            num_columns = 0;
            token = strtok(line, DELIMITER);

            while (token && num_columns < CSV_MAX_COLUMNS) {
                switch (num_columns) {
                    case 0:
                        strcpy(person->name, token);
                        break;
                    case 1:
                        person->age = atoi(token);
                        break;
                    case 2:
                        person->salary = atof(token);
                        break;
                    default:
                        /* Ignore the rest */
                        break;
                }

                token = strtok(NULL, DELIMITER);
                num_columns++;
            }
        }
    }
}

int main() {
    FILE *file;
    Person people[CSV_MAX_COLUMNS];
    int num_people;

    file = fopen("input.csv", "r");

    if (file) {
        read_csv(file, people, &num_people);
        fclose(file);

        printf("Read %d people from the CSV file:\n", num_people);

        for (int i = 0; i < num_people; i++) {
            printf("%s (%d years old, %.2f dollars)\n", people[i].name, people[i].age, people[i].salary);
        }
    } else {
        perror("Error opening the file");
    }

    return 0;
}