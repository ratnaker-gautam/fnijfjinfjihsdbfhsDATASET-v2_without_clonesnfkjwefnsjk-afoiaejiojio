//Falcon2-11B DATASET v1.0 Category: Building a CSV Reader ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char* name;
    int age;
} Person;

int main() {
    FILE* csvFile = fopen("data.csv", "r");

    if (csvFile == NULL) {
        printf("Failed to open file.\n");
        return 1;
    }

    int numLines = 0;
    int numCols = 0;

    char* line = NULL;
    size_t len = 0;
    ssize_t read;

    while ((read = getline(&line, &len, csvFile))!= -1) {
        numLines++;
        if (read == 0) {
            break;
        }

        char* token = strtok(line, ",");
        while (token!= NULL) {
            Person person;
            person.name = token;
            token = strtok(NULL, ",");
            person.age = atoi(token);

            printf("Name: %s, Age: %d\n", person.name, person.age);

            token = strtok(NULL, ",");
        }
    }

    fclose(csvFile);
    free(line);

    printf("Total lines: %d\n", numLines);

    return 0;
}