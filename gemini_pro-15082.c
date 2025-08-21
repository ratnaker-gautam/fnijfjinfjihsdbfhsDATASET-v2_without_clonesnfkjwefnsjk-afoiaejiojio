//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CASE_OF_MISSING_DATA "Elementary, my dear Watson!"
#define CASE_OF_WRONG_TYPE "It's a simple case of mistaken identity!"
#define CASE_OF_NULL_POINTER "Watson, it's an empty mind palace!"
#define CASE_OF_SUCCESS "The game is afoot!"

int main() {
    int age;
    char *name = NULL;
    char *buff = NULL;

    // Attempt to gather evidence
    printf("Watson, enter the suspect's age: ");
    if (scanf("%d", &age) != 1) {
        fprintf(stderr, "Elementary, my dear Watson! You failed to provide the suspect's age.\n");
        return EXIT_FAILURE;
    }

    // Examine the evidence
    printf("Excellent, Watson! Now, enter the suspect's name: ");
    if ((name = malloc(256)) == NULL) {
        fprintf(stderr, "Watson, it's an empty mind palace! Memory allocation failed.\n");
        return EXIT_FAILURE;
    }

    if (scanf("%255s", name) != 1) {
        fprintf(stderr, "It's a simple case of mistaken identity! Invalid input for the suspect's name.\n");
        return EXIT_FAILURE;
    }

    printf("Watson, provide additional notes on the suspect: ");
    if ((buff = malloc(1024)) == NULL) {
        fprintf(stderr, "Watson, it's an empty mind palace! Memory allocation failed.\n");
        return EXIT_FAILURE;
    }

    if (fgets(buff, 1024, stdin) == NULL) {
        fprintf(stderr, "Elementary, my dear Watson! You failed to provide additional notes on the suspect.\n");
        return EXIT_FAILURE;
    }

    // Deduce the outcome
    printf("\nThe evidence gathered is as follows:\n");
    printf("Age: %d\n", age);
    printf("Name: %s\n", name);
    printf("Notes: %s\n", buff);

    // Conclude the case
    printf("\nElementary, my dear Watson! The case is closed with the following deductions:\n");

    // Check for missing data
    if (age == 0 || strlen(name) == 0 || strlen(buff) == 0) {
        fprintf(stderr, "%s\n", CASE_OF_MISSING_DATA);
        return EXIT_FAILURE;
    }

    // Check for wrong type
    if (age < 0 || !isalpha(name[0])) {
        fprintf(stderr, "%s\n", CASE_OF_WRONG_TYPE);
        return EXIT_FAILURE;
    }

    // Check for null pointers
    if (name == NULL || buff == NULL) {
        fprintf(stderr, "%s\n", CASE_OF_NULL_POINTER);
        return EXIT_FAILURE;
    }

    // Success!
    printf("%s\n", CASE_OF_SUCCESS);
    return EXIT_SUCCESS;
}