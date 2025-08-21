//GEMINI-pro DATASET v1.0 Category: File handling ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char *name;
    int age;
    char *hobby;
} Person;

int main() {
    // Open a file for writing
    FILE *file = fopen("people.txt", "w");
    if (file == NULL) {
        printf("Error opening file!\n");
        return EXIT_FAILURE;
    }

    // Create an array of people
    Person people[] = {
        {"Alice", 22, "Reading"},
        {"Bob", 25, "Hiking"},
        {"Carol", 28, "Dancing"},
        {"Dave", 30, "Cooking"}
    };

    // Write the people to the file
    for (int i = 0; i < 4; i++) {
        fprintf(file, "%s is %d years old and loves %s.\n",
            people[i].name, people[i].age, people[i].hobby);
    }

    // Close the file
    fclose(file);

    // Open the file for reading
    file = fopen("people.txt", "r");
    if (file == NULL) {
        printf("Error opening file!\n");
        return EXIT_FAILURE;
    }

    // Read the people from the file
    char line[256];
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }

    // Close the file
    fclose(file);

    return EXIT_SUCCESS;
}