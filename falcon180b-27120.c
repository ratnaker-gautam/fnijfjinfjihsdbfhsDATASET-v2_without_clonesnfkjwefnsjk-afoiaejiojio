//Falcon-180B DATASET v1.0 Category: File handling ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    char name[MAX_SIZE];
    int age;
    char address[MAX_SIZE];
} Person;

FILE* openFile(char* filename, char* mode) {
    FILE* file;
    file = fopen(filename, mode);
    if (file == NULL) {
        printf("Error: Unable to open file\n");
        exit(1);
    }
    return file;
}

void closeFile(FILE* file) {
    fclose(file);
}

int readFile(FILE* file, Person* person) {
    char line[MAX_SIZE];
    int count = 0;
    while (fgets(line, MAX_SIZE, file)!= NULL) {
        if (count == 0) {
            strcpy(person->name, line);
        }
        else if (count == 1) {
            person->age = atoi(line);
        }
        else if (count == 2) {
            strcpy(person->address, line);
        }
        count++;
    }
    return count;
}

int writeFile(FILE* file, Person* person) {
    fprintf(file, "%s\n", person->name);
    fprintf(file, "%d\n", person->age);
    fprintf(file, "%s\n", person->address);
    return 3;
}

int main() {
    Person person1;
    Person person2;
    FILE* file;

    strcpy(person1.name, "John Doe");
    person1.age = 25;
    strcpy(person1.address, "123 Main St");

    strcpy(person2.name, "Jane Smith");
    person2.age = 30;
    strcpy(person2.address, "456 Elm St");

    file = openFile("people.txt", "w");
    writeFile(file, &person1);
    writeFile(file, &person2);
    closeFile(file);

    file = openFile("people.txt", "r");
    int count = readFile(file, &person1);
    printf("Name: %s\nAge: %d\nAddress: %s\n", person1.name, person1.age, person1.address);
    count = readFile(file, &person2);
    printf("Name: %s\nAge: %d\nAddress: %s\n", person2.name, person2.age, person2.address);
    closeFile(file);

    return 0;
}