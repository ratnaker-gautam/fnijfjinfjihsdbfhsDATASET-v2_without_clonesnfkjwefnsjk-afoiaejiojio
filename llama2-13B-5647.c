//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STRING_LENGTH 1024
#define MAX_DIGITS 10

// Structure to store the data
struct data {
    char *name;
    int age;
    double salary;
};

// Function to read data from a file
void readData(FILE *file, struct data *data) {
    char line[MAX_STRING_LENGTH];
    int i = 0;

    while (fgets(line, MAX_STRING_LENGTH, file) != NULL) {
        // Tokenize the line using space as delimiter
        char *tokens[MAX_DIGITS];
        tokenize(line, tokens, MAX_DIGITS);

        // Extract the name, age, and salary
        data[i].name = tokens[0];
        data[i].age = atoi(tokens[1]);
        data[i].salary = atof(tokens[2]);

        // Increment the index
        i++;
    }
}

// Function to tokenize a string using space as delimiter
void tokenize(char *str, char **tokens, int maxTokens) {
    char *token = strtok(str, " ");

    int i = 0;
    while (token != NULL && i < maxTokens) {
        tokens[i] = token;
        token = strtok(NULL, " ");
        i++;
    }
}

int main() {
    // File to read data from
    FILE *file = fopen("data.txt", "r");

    // Struct to store the data
    struct data data[10];

    // Read data from the file
    readData(file, data);

    // Print the data
    for (int i = 0; i < 10; i++) {
        printf("%s %d %f\n", data[i].name, data[i].age, data[i].salary);
    }

    // Close the file
    fclose(file);

    return 0;
}