//Falcon-180B DATASET v1.0 Category: File handling ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1000

typedef struct {
    char *name;
    char *email;
    int age;
} Person;

bool read_line_into_buffer(char *buffer, FILE *file) {
    char ch;
    int i = 0;
    while ((ch = fgetc(file))!= EOF && ch!= '\n') {
        if (i >= MAX_LINE_LENGTH - 1) {
            printf("Error: Line too long\n");
            return false;
        }
        buffer[i++] = ch;
    }
    buffer[i] = '\0';
    return true;
}

bool parse_person_line(char *line, Person *person) {
    char *token;
    int i = 0;
    while ((token = strtok(line, ","))!= NULL) {
        switch (i) {
            case 0:
                person->name = strdup(token);
                break;
            case 1:
                person->email = strdup(token);
                break;
            case 2:
                person->age = atoi(token);
                break;
            default:
                printf("Error: Invalid line format\n");
                return false;
        }
        i++;
    }
    return true;
}

void print_person(Person *person) {
    printf("Name: %s\n", person->name);
    printf("Email: %s\n", person->email);
    printf("Age: %d\n", person->age);
}

void free_person(Person *person) {
    free(person->name);
    free(person->email);
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    Person person;

    file = fopen("people.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file\n");
        return 1;
    }

    while (read_line_into_buffer(line, file)) {
        if (!parse_person_line(line, &person)) {
            continue;
        }
        print_person(&person);
    }

    fclose(file);
    free_person(&person);

    return 0;
}