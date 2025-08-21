//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024

typedef struct {
    char name[MAX_LINE_SIZE];
    int age;
    char address[MAX_LINE_SIZE];
} Person;

int main() {
    FILE *file;
    char line[MAX_LINE_SIZE];
    int num_people = 0;
    Person *people = NULL;

    file = fopen("people.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        num_people++;
    }

    people = (Person *) malloc(num_people * sizeof(Person));

    rewind(file);

    int i = 0;
    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        sscanf(line, "%s %d %s", people[i].name, &people[i].age, people[i].address);
        i++;
    }

    fclose(file);

    printf("Number of people: %d\n", num_people);

    for (i = 0; i < num_people; i++) {
        printf("Name: %s\nAge: %d\nAddress: %s\n\n", people[i].name, people[i].age, people[i].address);
    }

    free(people);

    return 0;
}