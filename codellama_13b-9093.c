//Code Llama-13B DATASET v1.0 Category: Building a CSV Reader ; Style: post-apocalyptic
// post_apocalyptic_csv_reader.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CSV_FILE "post_apocalyptic_data.csv"

typedef struct {
    char name[100];
    int age;
    char city[50];
    char occupation[50];
} Person;

int main() {
    FILE *fp;
    char line[100];
    Person person;

    fp = fopen(CSV_FILE, "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", CSV_FILE);
        return 1;
    }

    while (fgets(line, 100, fp) != NULL) {
        char *token;
        int i = 0;

        token = strtok(line, ",");
        while (token != NULL) {
            switch (i) {
                case 0:
                    strcpy(person.name, token);
                    break;
                case 1:
                    person.age = atoi(token);
                    break;
                case 2:
                    strcpy(person.city, token);
                    break;
                case 3:
                    strcpy(person.occupation, token);
                    break;
                default:
                    break;
            }
            token = strtok(NULL, ",");
            i++;
        }

        printf("Name: %s\n", person.name);
        printf("Age: %d\n", person.age);
        printf("City: %s\n", person.city);
        printf("Occupation: %s\n", person.occupation);
        printf("\n");
    }

    fclose(fp);
    return 0;
}