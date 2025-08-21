//Falcon-180B DATASET v1.0 Category: File handling ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define MAX_NAME_SIZE 50

typedef struct {
    char name[MAX_NAME_SIZE];
    int age;
    int status; // 0 = alive, 1 = dead
} Person;

void generate_name(char* name) {
    char first_letter = rand() % 26 + 'a';
    name[0] = first_letter;
    for (int i = 1; i < MAX_NAME_SIZE - 1; i++) {
        name[i] = rand() % 26 + 'a';
    }
    name[MAX_NAME_SIZE - 1] = '\0';
}

int main() {
    srand(time(NULL));

    FILE* file = fopen("people.txt", "w");
    if (file == NULL) {
        printf("Error: failed to create file.\n");
        return 1;
    }

    Person people[SIZE];
    for (int i = 0; i < SIZE; i++) {
        generate_name(people[i].name);
        people[i].age = rand() % 100;
        people[i].status = rand() % 2;
    }

    for (int i = 0; i < SIZE; i++) {
        fprintf(file, "%s %d %d\n", people[i].name, people[i].age, people[i].status);
    }

    fclose(file);

    FILE* input_file = fopen("people.txt", "r");
    if (input_file == NULL) {
        printf("Error: failed to open file.\n");
        return 1;
    }

    Person temp_person;
    while (fscanf(input_file, "%s %d %d", temp_person.name, &temp_person.age, &temp_person.status)!= EOF) {
        printf("%s %d %d\n", temp_person.name, temp_person.age, temp_person.status);
    }

    fclose(input_file);

    return 0;
}