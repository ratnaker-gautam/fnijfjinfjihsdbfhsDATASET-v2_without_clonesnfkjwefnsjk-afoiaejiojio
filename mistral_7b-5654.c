//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[20];
    int age;
    float weight;
} Person;

void writeFile(Person p) {
    FILE *fp;
    char fileName[20] = "person.dat";

    fp = fopen(fileName, "wb"); // write binary file

    if (fp == NULL) {
        printf("Unable to open file\n");
        exit(EXIT_FAILURE);
    }

    fwrite(&p, sizeof(Person), 1, fp); // write structure to file
    fclose(fp);

    printf("Person data written to file successfully\n");
}

void readFile() {
    FILE *fp;
    char fileName[20] = "person.dat";
    Person p;

    fp = fopen(fileName, "rb"); // read binary file

    if (fp == NULL) {
        printf("Unable to open file\n");
        exit(EXIT_FAILURE);
    }

    fread(&p, sizeof(Person), 1, fp); // read structure from file
    fclose(fp);

    printf("Name: %s\n", p.name);
    printf("Age: %d\n", p.age);
    printf("Weight: %.2f\n", p.weight);
}

int main() {
    Person john = {"John Doe", 25, 70.5};

    writeFile(john);
    readFile();

    return 0;
}