//MISTRAL-7B DATASET v1.0 Category: Error handling ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 50

void check_memory(void* ptr) {
    if (ptr == NULL) {
        fprintf(stderr, "Error: Failed to allocate memory\n");
        exit(EXIT_FAILURE);
    }
}

void check_input(char* input) {
    if (strlen(input) > MAX_SIZE) {
        fprintf(stderr, "Error: Input is too long\n");
        exit(EXIT_FAILURE);
    }
}

int main() {
    char input[MAX_SIZE];
    int* num_ptr;
    int num;

    printf("Welcome to the grateful error handling program! Please enter a number:\n");
    fgets(input, MAX_SIZE, stdin);
    check_input(input);
    num = atoi(input);

    printf("You entered the number: %d\n", num);

    num_ptr = (int*) malloc(sizeof(int) * num);
    check_memory(num_ptr);

    for (int i = 0; i < num; i++) {
        printf("Enter a number for index %d: ", i);
        fgets(input, MAX_SIZE, stdin);
        check_input(input);
        num_ptr[i] = atoi(input);
    }

    printf("\nThe numbers you entered are:\n");
    for (int i = 0; i < num; i++) {
        printf("%d ", num_ptr[i]);
    }

    printf("\nThank you for using our program! Your numbers have been saved.\n");

    free(num_ptr);

    return EXIT_SUCCESS;
}