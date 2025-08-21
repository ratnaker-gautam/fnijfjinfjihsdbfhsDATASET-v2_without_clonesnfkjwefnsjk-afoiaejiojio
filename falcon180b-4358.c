//Falcon-180B DATASET v1.0 Category: File handling ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 100
#define MAX_LINE_LEN 200

typedef struct {
    char name[MAX_STR_LEN];
    int id;
} Student;

typedef struct {
    char name[MAX_STR_LEN];
    char address[MAX_STR_LEN];
} Address;

typedef struct {
    char name[MAX_STR_LEN];
    Address address;
    Student student;
} Person;

typedef struct {
    char name[MAX_STR_LEN];
    Person person;
} Family;

FILE *file;

void create_file(char *filename) {
    file = fopen(filename, "w+");
    if (file == NULL) {
        printf("Error creating file.\n");
        exit(1);
    }
}

void close_file() {
    fclose(file);
}

void write_family(Family *family) {
    fprintf(file, "Family name: %s\n", family->name);
    fprintf(file, "Person name: %s\n", family->person.name);
    fprintf(file, "Person address: %s\n", family->person.address.address);
    fprintf(file, "Person student name: %s\n", family->person.student.name);
    fprintf(file, "Person student id: %d\n\n", family->person.student.id);
}

void read_family(Family *family) {
    char line[MAX_LINE_LEN];
    fgets(line, MAX_LINE_LEN, file);
    strcpy(family->name, line);

    fgets(line, MAX_LINE_LEN, file);
    strcpy(family->person.name, line);

    fgets(line, MAX_LINE_LEN, file);
    strcpy(family->person.address.address, line);

    fgets(line, MAX_LINE_LEN, file);
    strcpy(family->person.student.name, line);
    family->person.student.id = atoi(line);
}

int main() {
    create_file("family.txt");

    Family family;
    strcpy(family.name, "Smith");
    strcpy(family.person.name, "John");
    strcpy(family.person.address.address, "123 Main St");
    strcpy(family.person.student.name, "Jane");
    family.person.student.id = 12345;

    write_family(&family);

    read_family(&family);

    printf("Family name: %s\n", family.name);
    printf("Person name: %s\n", family.person.name);
    printf("Person address: %s\n", family.person.address.address);
    printf("Person student name: %s\n", family.person.student.name);
    printf("Person student id: %d\n", family.person.student.id);

    close_file();

    return 0;
}