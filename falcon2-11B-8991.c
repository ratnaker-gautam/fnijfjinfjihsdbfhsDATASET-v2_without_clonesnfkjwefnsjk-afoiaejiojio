//Falcon2-11B DATASET v1.0 Category: Building a CSV Reader ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    int age;
    char *city;
} Person;

typedef struct {
    int count;
    Person **people;
} CSVReader;

CSVReader *readCSV(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error opening file '%s'\n", filename);
        return NULL;
    }

    CSVReader *reader = malloc(sizeof(CSVReader));
    if (!reader) {
        fprintf(stderr, "Out of memory\n");
        fclose(file);
        return NULL;
    }

    reader->count = 0;
    reader->people = malloc(sizeof(Person *) * 100);
    if (!reader->people) {
        fprintf(stderr, "Out of memory\n");
        free(reader);
        fclose(file);
        return NULL;
    }

    char line[256];
    int line_count = 0;
    while (fgets(line, sizeof(line), file)) {
        line[strcspn(line, "\r\n")] = '\0';
        if (strlen(line) == 0 || line[0] == '#') {
            continue;
        }

        char *name = strtok(line, ",");
        int age = atoi(strtok(NULL, ","));
        char *city = strtok(NULL, ",");

        Person *person = malloc(sizeof(Person));
        if (!person) {
            fprintf(stderr, "Out of memory\n");
            free(reader);
            fclose(file);
            return NULL;
        }

        person->name = strdup(name);
        person->age = age;
        person->city = strdup(city);

        reader->people[reader->count] = person;
        reader->count++;
    }

    fclose(file);
    return reader;
}

void freeCSV(CSVReader *reader) {
    if (!reader) {
        return;
    }

    for (int i = 0; i < reader->count; i++) {
        free(reader->people[i]->name);
        free(reader->people[i]->city);
        free(reader->people[i]);
    }

    free(reader->people);
    free(reader);
}

int main() {
    CSVReader *reader = readCSV("people.csv");
    if (!reader) {
        return 1;
    }

    printf("Number of people: %d\n", reader->count);

    for (int i = 0; i < reader->count; i++) {
        Person *person = reader->people[i];
        printf("Name: %s, Age: %d, City: %s\n", person->name, person->age, person->city);
    }

    freeCSV(reader);
    return 0;
}