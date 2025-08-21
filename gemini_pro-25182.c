//GEMINI-pro DATASET v1.0 Category: Periodic Table Quiz ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//Constants
#define NUM_ELEMENTS 118
#define MAX_NAME_LENGTH 20
#define MAX_SYMBOL_LENGTH 2

//Structure for an element
typedef struct {
    char name[MAX_NAME_LENGTH];
    char symbol[MAX_SYMBOL_LENGTH];
    int atomic_number;
    float atomic_mass;
} element;

//Function to print the periodic table
void print_periodic_table(element *elements) {
    //Print the header
    printf("%-20s%-2s%-10s%-10s\n", "Name", "Symbol", "Atomic Number", "Atomic Mass");

    //Print the elements
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        printf("%-20s%-2s%-10d%-10.2f\n", elements[i].name, elements[i].symbol, elements[i].atomic_number, elements[i].atomic_mass);
    }
}

//Function to quiz the user on the periodic table
void quiz_periodic_table(element *elements) {
    //Get the user's input
    char input[MAX_NAME_LENGTH];
    printf("Enter the name of an element: ");
    scanf("%s", input);

    //Find the element in the periodic table
    int index = -1;
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        if (strcmp(input, elements[i].name) == 0) {
            index = i;
            break;
        }
    }

    //Print the element's information
    if (index == -1) {
        printf("Element not found.\n");
    } else {
        printf("Name: %s\n", elements[index].name);
        printf("Symbol: %s\n", elements[index].symbol);
        printf("Atomic Number: %d\n", elements[index].atomic_number);
        printf("Atomic Mass: %.2f\n", elements[index].atomic_mass);
    }
}

//Main function
int main() {
    //Create an array of elements
    element elements[NUM_ELEMENTS];

    //Initialize the array of elements
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        strcpy(elements[i].name, "Element");
        strcpy(elements[i].symbol, "El");
        elements[i].atomic_number = i + 1;
        elements[i].atomic_mass = i + 1.0;
    }

    //Print the periodic table
    print_periodic_table(elements);

    //Quiz the user on the periodic table
    quiz_periodic_table(elements);

    return 0;
}