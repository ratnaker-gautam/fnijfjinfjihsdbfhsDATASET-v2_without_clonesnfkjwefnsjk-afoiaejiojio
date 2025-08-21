//MISTRAL-7B DATASET v1.0 Category: Memory management ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

typedef struct Person {
    int age;
    char name[20];
} Person;

int main() {

    // Allocate memory for an array of integers using malloc
    int *numbers = (int *)malloc(10 * sizeof(int));

    if (numbers == NULL) {
        printf("Error: Unable to allocate memory for numbers.\n");
        return 1;
    }

    // Initialize the array with values
    for (int i = 0; i < 10; i++) {
        numbers[i] = i * i;
    }

    // Display the contents of the array
    printf("Contents of the first array:\n");
    for (int i = 0; i < 10; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");

    // Allocate memory for another array of integers using calloc
    int *squares = (int *)calloc(10, sizeof(int));

    if (squares == NULL) {
        printf("Error: Unable to allocate memory for squares.\n");
        free(numbers);
        return 1;
    }

    // Initialize the second array with values
    for (int i = 0; i < 10; i++) {
        squares[i] = i * i;
    }

    // Display the contents of the second array
    printf("Contents of the second array:\n");
    for (int i = 0; i < 10; i++) {
        printf("%d ", squares[i]);
    }
    printf("\n");

    // Compare and print which array has larger elements
    int larger = (numbers[0] > squares[0]) ? numbers : squares;
    printf("The %s array has larger elements.\n", (larger == numbers) ? "first" : "second");

    // Free the allocated memory
    free(numbers);
    free(squares);

    // Allocate memory for a structure using malloc
    Person *person = (Person *)malloc(sizeof(Person));

    if (person == NULL) {
        printf("Error: Unable to allocate memory for person.\n");
        return 1;
    }

    // Initialize the structure fields
    person->age = 30;
    strcpy(person->name, "John Doe");

    // Display the structure contents
    printf("Person structure contents:\n");
    printf("Age: %d\n", person->age);
    printf("Name: %s\n", person->name);

    // Free the allocated memory for the structure
    free(person);

    return 0;
}