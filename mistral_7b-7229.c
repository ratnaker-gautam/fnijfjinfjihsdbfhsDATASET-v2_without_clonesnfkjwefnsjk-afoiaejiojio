//MISTRAL-7B DATASET v1.0 Category: Building a JSON Parser ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Person {
    char name[50];
    int age;
} Person;

typedef struct JSON_KeyValue {
    char key[50];
    char value[100];
} JSON_KeyValue;

void json_parser(char *json_string, Person *person) {
    JSON_KeyValue keyValue[10];
    int i = 0, index = 0;
    char *token;
    char key[50], value[100];

    token = strtok(json_string, "{[,]}:");
    strcpy(keyValue[i].key, token);

    while (strcmp(token, "}") != 0) {
        token = strtok(NULL, "{[,]}:");

        if (strstr(token, ":") != NULL) {
            strcpy(token, strtok(NULL, ","));
            sscanf(token, "%s%s", key, value);

            if (strcmp(key, "name") == 0) {
                strcpy(person->name, value);
            } else if (strcmp(key, "age") == 0) {
                sscanf(value, "%d", &person->age);
            }
        }

        i++;
    }
}

int main() {
    char json_string[150] = "{ \"name\": \"John Doe\", \"age\": 30 }";
    Person person;

    json_parser(json_string, &person);

    printf("Name: %s\nAge: %d\n", person.name, person.age);

    return 0;
}