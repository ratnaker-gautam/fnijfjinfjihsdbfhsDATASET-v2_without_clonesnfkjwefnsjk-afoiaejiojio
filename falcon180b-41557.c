//Falcon-180B DATASET v1.0 Category: File handling ; Style: Romeo and Juliet
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_LINE_LEN 1024

typedef struct {
    char *name;
    int age;
} Person;

typedef struct {
    Person *people;
    int count;
} Population;

Population read_population(FILE *file) {
    Population pop = {NULL, 0};
    char line[MAX_LINE_LEN];
    while(fgets(line, MAX_LINE_LEN, file)) {
        char *name = strtok(line, ",");
        int age = atoi(strtok(NULL, ","));
        Person *person = malloc(sizeof(Person));
        person->name = strdup(name);
        person->age = age;
        add_person(&pop, person);
    }
    return pop;
}

void add_person(Population *pop, Person *person) {
    pop->people = realloc(pop->people, sizeof(Person) * (pop->count + 1));
    pop->people[pop->count] = *person;
    pop->count++;
}

void print_population(Population pop) {
    for(int i = 0; i < pop.count; i++) {
        printf("%s is %d years old.\n", pop.people[i].name, pop.people[i].age);
    }
}

void write_population(FILE *file, Population pop) {
    for(int i = 0; i < pop.count; i++) {
        fprintf(file, "%s,%d\n", pop.people[i].name, pop.people[i].age);
    }
}

int main() {
    FILE *input_file = fopen("romeo_and_juliet.txt", "r");
    if(input_file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    Population romeo_and_juliet = read_population(input_file);
    print_population(romeo_and_juliet);

    FILE *output_file = fopen("output.txt", "w");
    if(output_file == NULL) {
        printf("Error: Could not open output file.\n");
        return 1;
    }

    write_population(output_file, romeo_and_juliet);
    fclose(output_file);

    free(romeo_and_juliet.people);
    return 0;
}