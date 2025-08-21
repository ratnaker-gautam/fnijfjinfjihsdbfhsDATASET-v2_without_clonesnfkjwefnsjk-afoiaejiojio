//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>

typedef struct {
    char *name;
    int age;
    float height;
} Person;

void surreal_metadata_extractor(char *filename) {
    FILE *fp;
    char line[1024];
    char *token;
    Person person = {NULL, 0, 0};

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: File not found.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        // Extract name
        token = strtok(line, " ");
        if (token!= NULL && strcmp(token, "Name:") == 0) {
            person.name = strtok(NULL, " ");
        }

        // Extract age
        token = strtok(NULL, " ");
        if (token!= NULL && strcmp(token, "Age:") == 0) {
            person.age = atoi(strtok(NULL, " "));
        }

        // Extract height
        token = strtok(NULL, " ");
        if (token!= NULL && strcmp(token, "Height:") == 0) {
            person.height = atof(strtok(NULL, " "));
        }
    }

    fclose(fp);

    // Print extracted metadata
    printf("Name: %s\n", person.name);
    printf("Age: %d\n", person.age);
    printf("Height: %.2f\n", person.height);
}

int main() {
    surreal_metadata_extractor("metadata.txt");
    return 0;
}