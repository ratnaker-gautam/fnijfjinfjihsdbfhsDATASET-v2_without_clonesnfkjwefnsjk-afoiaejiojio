//Falcon-180B DATASET v1.0 Category: File handling ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 1000

typedef struct {
    char *name;
    int age;
} Person;

int main() {
    FILE *file;
    char filename[MAX_LINE];
    Person *people;
    int num_people;
    int i;

    // get filename from user
    printf("Enter filename: ");
    fgets(filename, MAX_LINE, stdin);

    // open file
    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // count number of people in file
    rewind(file);
    num_people = 0;
    while (fgets(filename, MAX_LINE, file)!= NULL) {
        num_people++;
    }

    // allocate memory for people array
    people = (Person *) malloc(num_people * sizeof(Person));

    // read people from file
    rewind(file);
    i = 0;
    while (fgets(filename, MAX_LINE, file)!= NULL) {
        char *line = strtok(filename, ",");
        people[i].name = strdup(line);
        line = strtok(NULL, ",");
        people[i].age = atoi(line);
        i++;
    }

    // sort people by age
    for (i = 0; i < num_people - 1; i++) {
        int j = i + 1;
        while (j < num_people && people[j].age < people[i].age) {
            Person temp = people[i];
            people[i] = people[j];
            people[j] = temp;
            j++;
        }
    }

    // print people to console
    for (i = 0; i < num_people; i++) {
        printf("%s is %d years old.\n", people[i].name, people[i].age);
    }

    // free memory and close file
    for (i = 0; i < num_people; i++) {
        free(people[i].name);
    }
    free(people);
    fclose(file);

    return 0;
}