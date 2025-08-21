//MISTRAL-7B DATASET v1.0 Category: Building a CSV Reader ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define CSV_MAGIC "CSV-1999"
#define BUFFER_SIZE 1024

typedef struct {
    char name[50];
    int age;
    float height;
    bool is_male;
} Person;

void csv_parse_line(char* line, Person* person) {
    char* token;
    int index = 0;

    strcpy(person->name, "");
    person->age = 0;
    person->height = 0.0;
    person->is_male = false;

    token = strtok(line, ",");
    index = 0;

    while (token != NULL) {
        switch (index++) {
            case 0:
                strcpy(person->name, token);
                break;
            case 1:
                person->age = atoi(token);
                break;
            case 2:
                person->height = atof(token);
                break;
            case 3:
                person->is_male = (strcmp(token, "M") == 0) || (strcmp(token, "m") == 0);
                break;
            default:
                printf("Invalid index: %d\n", index);
                exit(1);
        }

        token = strtok(NULL, ",");
    }
}

bool check_csv_file(FILE* file) {
    char magic[6];
    fread(magic, sizeof(magic), 1, file);

    if (strcmp(magic, CSV_MAGIC) != 0) {
        perror("Invalid CSV file.");
        return false;
    }

    return true;
}

int main(int argc, char* argv[]) {
    FILE* file;
    char buffer[BUFFER_SIZE];
    Person person;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <csv_file>\n", argv[0]);
        exit(1);
    }

    file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file.");
        exit(1);
    }

    if (!check_csv_file(file)) {
        fclose(file);
        exit(1);
    }

    while (fgets(buffer, BUFFER_SIZE, file) != NULL) {
        csv_parse_line(buffer, &person);
        printf("%s (%d years old, %.2f meters tall, %s)\n", person.name, person.age, person.height, person.is_male ? "Male" : "Female");
    }

    fclose(file);
    return 0;
}