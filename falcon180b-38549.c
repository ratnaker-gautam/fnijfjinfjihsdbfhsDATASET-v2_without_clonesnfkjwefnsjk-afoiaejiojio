//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024

typedef struct {
    char *name;
    int age;
    float salary;
} Person;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_SIZE];
    Person people[100];
    int count = 0;
    int age_sum = 0;
    float salary_sum = 0;

    fp = fopen("data.csv", "r");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        char *token = strtok(line, ",");
        if (token == NULL) {
            continue;
        }

        Person *person = &people[count++];
        person->name = strdup(token);

        token = strtok(NULL, ",");
        if (token == NULL) {
            continue;
        }

        person->age = atoi(token);
        age_sum += person->age;

        token = strtok(NULL, ",");
        if (token == NULL) {
            continue;
        }

        person->salary = atof(token);
        salary_sum += person->salary;
    }

    fclose(fp);

    printf("Total number of people: %d\n", count);
    printf("Average age: %.2f\n", (float)age_sum / count);
    printf("Total salary: $%.2f\n", salary_sum);

    return 0;
}