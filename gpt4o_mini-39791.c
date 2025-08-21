//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_FUNCTIONS 10
#define MAX_NAME_LENGTH 20

// Define a structure for the function database
typedef struct Function {
    char name[MAX_NAME_LENGTH];
    double (*func)(double);
    struct Function *next;
} Function;

// Function prototypes
double square(double x);
double cube(double x);
double factorial(double x);
double sine(double x);
double cosine(double x);
void addFunction(Function **head, const char *name, double (*func)(double));
void queryFunction(Function *head, const char *name);
void freeFunctions(Function *head);

int main() {
    Function *functionList = NULL;

    // Add functions to the "database"
    addFunction(&functionList, "square", square);
    addFunction(&functionList, "cube", cube);
    addFunction(&functionList, "factorial", factorial);
    addFunction(&functionList, "sine", sine);
    addFunction(&functionList, "cosine", cosine);

    char query[MAX_NAME_LENGTH];
    printf("Welcome to the Math Function Database!\n");
    printf("Available functions: square, cube, factorial, sine, cosine.\n");
    
    while (1) {
        printf("Enter function name and value (or 'exit' to quit): ");
        fgets(query, sizeof(query), stdin);
        
        // Remove newline character from input
        query[strcspn(query, "\n")] = 0;
        
        if (strcmp(query, "exit") == 0) {
            break;
        }

        char name[MAX_NAME_LENGTH];
        double value;
        if (sscanf(query, "%s %lf", name, &value) != 2) {
            printf("Invalid input. Please enter in format 'function_name value'.\n");
            continue;
        }

        // Query the function
        queryFunction(functionList, name);
        printf("Result: %.2f\n", functionList->func(value));
    }

    freeFunctions(functionList);
    return 0;
}

// Function Definitions
double square(double x) {
    return x * x;
}

double cube(double x) {
    return x * x * x;
}

double factorial(double x) {
    if (x < 0) return -1; // Return -1 for negative inputs (undefined)
    if (x == 0 || x == 1) return 1;
    double result = 1;
    for (int i = 2; i <= (int)x; i++) {
        result *= i;
    }
    return result;
}

double sine(double x) {
    return sin(x);
}

double cosine(double x) {
    return cos(x);
}

void addFunction(Function **head, const char *name, double (*func)(double)) {
    Function *newFunction = (Function *)malloc(sizeof(Function));
    if (newFunction == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }
    strncpy(newFunction->name, name, MAX_NAME_LENGTH);
    newFunction->func = func;
    newFunction->next = *head;
    *head = newFunction;
}

void queryFunction(Function *head, const char *name) {
    Function *current = head;
    while (current != NULL) {
        if (strcmp(current->name, name) == 0) {
            return current; // We found the function
        }
        current = current->next;
    }
    printf("Function not found: %s\n", name);
}

void freeFunctions(Function *head) {
    Function *current = head;
    while (current != NULL) {
        Function *temp = current;
        current = current->next;
        free(temp);
    }
}