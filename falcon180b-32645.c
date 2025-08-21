//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024
#define MAX_TOKENS 1000
#define DELIMITER ','

typedef struct {
    char *name;
    int age;
} Person;

int main() {
    FILE *fp;
    char line[MAX_LINE_SIZE];
    char *token;
    Person people[MAX_TOKENS];
    int count = 0;

    // Open the CSV file
    fp = fopen("data.csv", "r");
    if (fp == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    // Read the header line
    fgets(line, MAX_LINE_SIZE, fp);

    // Parse the header line to get the column names
    token = strtok(line, DELIMITER);
    while (token!= NULL) {
        printf("%s\n", token);
        token = strtok(NULL, DELIMITER);
    }

    // Read the data lines
    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        // Parse the line into tokens
        token = strtok(line, DELIMITER);
        while (token!= NULL) {
            // Convert the age from a string to an integer
            int age = atoi(token);

            // Create a new person object and add it to the array
            Person p = {.name = strdup(token),.age = age};
            people[count++] = p;

            // Move to the next token
            token = strtok(NULL, DELIMITER);
        }
    }

    // Print out the data
    for (int i = 0; i < count; i++) {
        printf("Name: %s, Age: %d\n", people[i].name, people[i].age);
    }

    // Close the file
    fclose(fp);

    return 0;
}