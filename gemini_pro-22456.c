//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
    int id;
    char *name;
    int age;
    char *gender;
    float salary;
} Employee;

int main() {
    // Load data from a file
    FILE *fp = fopen("data.csv", "r");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Count the number of lines in the file
    int line_count = 0;
    char line[1024];
    while (fgets(line, 1024, fp)) {
        line_count++;
    }
    fclose(fp);

    // Allocate memory for the employees
    Employee *employees = malloc(sizeof(Employee) * line_count);
    if (employees == NULL) {
        perror("Error allocating memory");
        return EXIT_FAILURE;
    }

    // Read the data from the file again and populate the employees array
    fp = fopen("data.csv", "r");
    int i = 0;
    while (fgets(line, 1024, fp)) {
        char *token = strtok(line, ",");
        employees[i].id = atoi(token);
        token = strtok(NULL, ",");
        employees[i].name = strdup(token);
        token = strtok(NULL, ",");
        employees[i].age = atoi(token);
        token = strtok(NULL, ",");
        employees[i].gender = strdup(token);
        token = strtok(NULL, ",");
        employees[i].salary = atof(token);
        i++;
    }
    fclose(fp);

    // Print the employees
    for (i = 0; i < line_count; i++) {
        printf("ID: %d, Name: %s, Age: %d, Gender: %s, Salary: %f\n",
               employees[i].id, employees[i].name, employees[i].age, employees[i].gender, employees[i].salary);
    }

    // Free the memory allocated for the employees
    for (i = 0; i < line_count; i++) {
        free(employees[i].name);
        free(employees[i].gender);
    }
    free(employees);

    return EXIT_SUCCESS;
}