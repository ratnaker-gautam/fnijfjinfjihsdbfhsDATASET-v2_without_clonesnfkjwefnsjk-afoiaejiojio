//Falcon-180B DATASET v1.0 Category: Error handling ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 80

typedef struct {
    char *name;
    int age;
    char *occupation;
} Person;

int main(int argc, char *argv[]) {
    FILE *input_file = NULL;
    Person *people = NULL;
    int num_people = 0;
    int line_num = 0;

    // Open the input file
    input_file = fopen("input.txt", "r");

    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    // Read the header line
    char header[MAX_LINE_LENGTH];
    if (fgets(header, MAX_LINE_LENGTH, input_file) == NULL) {
        printf("Error: Could not read header line from input file.\n");
        fclose(input_file);
        return 1;
    }

    // Parse the header line to determine the number of columns
    char *token = strtok(header, ",");
    while (token!= NULL) {
        num_people++;
        token = strtok(NULL, ",");
    }

    // Allocate memory for the people array
    people = malloc(num_people * sizeof(Person));

    if (people == NULL) {
        printf("Error: Could not allocate memory for people array.\n");
        fclose(input_file);
        return 1;
    }

    // Read each line of the input file
    while (fgets(header, MAX_LINE_LENGTH, input_file)!= NULL) {
        line_num++;

        // Parse the line into the people array
        char *line = strdup(header);
        char *token = strtok(line, ",");
        int i = 0;
        while (token!= NULL && i < num_people) {
            switch (i) {
                case 0:
                    people[i].name = token;
                    break;
                case 1:
                    people[i].age = atoi(token);
                    break;
                case 2:
                    people[i].occupation = token;
                    break;
                default:
                    printf("Error: Input file has more columns than expected.\n");
                    fclose(input_file);
                    free(line);
                    for (int j = 0; j < i; j++) {
                        free(people[j].name);
                        free(people[j].occupation);
                    }
                    free(people);
                    return 1;
            }
            token = strtok(NULL, ",");
            i++;
        }
        free(line);
    }

    // Print the people array
    printf("Number of people: %d\n", num_people);
    for (int i = 0; i < num_people; i++) {
        printf("Name: %s\n", people[i].name);
        printf("Age: %d\n", people[i].age);
        printf("Occupation: %s\n\n", people[i].occupation);
    }

    // Free memory and close the input file
    for (int i = 0; i < num_people; i++) {
        free(people[i].name);
        free(people[i].occupation);
    }
    free(people);
    fclose(input_file);

    return 0;
}