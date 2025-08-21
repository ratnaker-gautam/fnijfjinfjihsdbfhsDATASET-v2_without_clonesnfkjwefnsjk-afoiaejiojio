//Falcon2-11B DATASET v1.0 Category: Building a CSV Reader ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LINE_LEN 1000

typedef struct {
    char* name;
    char* age;
    char* gender;
    char* city;
    char* country;
} person;

int read_csv(const char* filename, person** people, int* n_people) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return -1;
    }

    char line[MAX_LINE_LEN];
    int n_lines = 0;
    while (fgets(line, MAX_LINE_LEN, file)) {
        n_lines++;
    }
    fclose(file);

    if (n_lines < 1) {
        fprintf(stderr, "File is empty\n");
        return -1;
    }

    file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return -1;
    }

    person* people_buffer = (person*) malloc(sizeof(person) * MAX_LINE_LEN);
    if (people_buffer == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return -1;
    }

    int i = 0;
    while (fgets(line, MAX_LINE_LEN, file)) {
        int j = 0;
        for (; j < MAX_LINE_LEN; j++) {
            line[j] = tolower(line[j]);
        }
        line[j] = '\0';

        char* name = strtok(line, ",");
        char* age = strtok(NULL, ",");
        char* gender = strtok(NULL, ",");
        char* city = strtok(NULL, ",");
        char* country = strtok(NULL, ",");

        if (name == NULL || age == NULL || gender == NULL || city == NULL || country == NULL) {
            fprintf(stderr, "Invalid CSV format\n");
            return -1;
        }

        person temp = {name, age, gender, city, country};
        people_buffer[i] = temp;
        i++;
    }

    fclose(file);

    *people = people_buffer;
    *n_people = i;
    return 0;
}

int main() {
    const char* filename = "people.csv";
    person* people = NULL;
    int n_people = 0;

    if (read_csv(filename, &people, &n_people)!= 0) {
        return -1;
    }

    for (int i = 0; i < n_people; i++) {
        printf("Name: %s, Age: %s, Gender: %s, City: %s, Country: %s\n", people[i].name, people[i].age, people[i].gender, people[i].city, people[i].country);
    }

    free(people);
    return 0;
}