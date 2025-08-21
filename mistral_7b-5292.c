//MISTRAL-7B DATASET v1.0 Category: Building a CSV Reader ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char *name;
    int age;
    float height;
} Person;

int main(int argc, char **argv) {
    FILE *csvFile;
    char *line = NULL;
    size_t len = 0;
    ssize_t read;
    Person *people = NULL;

    if (argc < 2) {
        printf("Usage: %s <csv-file>\n", argv[0]);
        return 1;
    }

    csvFile = fopen(argv[1], "r");
    if (csvFile == NULL) {
        perror("Error opening CSV file");
        return 1;
    }

    printf("Welcome to the CSV Parser of Doom!\n");
    printf("Your file '%s' is about to be destroyed...\n", argv[1]);

    // Count the number of lines to allocate memory for people array
    size_t numPeople = 0;
    while ((read = getline(&line, &len, csvFile)) != -1) {
        numPeople++;
        free(line);
    }
    rewind(csvFile);

    people = calloc(numPeople, sizeof(Person));
    if (people == NULL) {
        perror("Error allocating memory for people");
        fclose(csvFile);
        return 1;
    }

    // Read the CSV data into the structure array
    size_t i = 0;
    while ((read = getline(&line, &len, csvFile)) != -1) {
        char *token = strtok(line, ",");
        Person *p = &people[i];

        p->name = strtok(NULL, ",");
        p->age = atoi(strtok(NULL, ","));
        p->height = atof(strtok(NULL, ","));

        printf("%s (%d years old, %.2f meters tall): %s\n", p->name, p->age, p->height, token);

        free(token);
        i++;
    }

    free(line);
    fclose(csvFile);

    // Free memory and exit
    free(people);
    return 0;
}