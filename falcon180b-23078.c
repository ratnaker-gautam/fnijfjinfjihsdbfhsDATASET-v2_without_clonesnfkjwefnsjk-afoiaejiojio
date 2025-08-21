//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    char address[MAX_NAME_LENGTH];
    char phone_number[MAX_NAME_LENGTH];
} Person;

void print_person(Person *person) {
    printf("Name: %s\n", person->name);
    printf("Age: %d\n", person->age);
    printf("Address: %s\n", person->address);
    printf("Phone Number: %s\n", person->phone_number);
}

int main() {
    FILE *file = fopen("resume.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    Person person;
    char line[MAX_NAME_LENGTH];
    while (fgets(line, MAX_NAME_LENGTH, file)!= NULL) {
        if (strcmp(line, "Name:") == 0) {
            fgets(line, MAX_NAME_LENGTH, file);
            strcpy(person.name, line);
        } else if (strcmp(line, "Age:") == 0) {
            fgets(line, MAX_NAME_LENGTH, file);
            person.age = atoi(line);
        } else if (strcmp(line, "Address:") == 0) {
            fgets(line, MAX_NAME_LENGTH, file);
            strcpy(person.address, line);
        } else if (strcmp(line, "Phone Number:") == 0) {
            fgets(line, MAX_NAME_LENGTH, file);
            strcpy(person.phone_number, line);
        }
    }

    print_person(&person);

    fclose(file);
    return 0;
}