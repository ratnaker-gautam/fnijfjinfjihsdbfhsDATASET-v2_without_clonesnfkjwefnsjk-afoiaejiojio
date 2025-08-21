//GPT-4o-mini DATASET v1.0 Category: Recursive ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

// Function prototypes
void printMenu();
void push(int stack[], int *top, int value);
int pop(int stack[], int *top);
int isFull(int top);
int isEmpty(int top);
void recursivePrint(int stack[], int top);
void sortStack(int stack[], int top);

// Main function
int main() {
    int stack[MAX_SIZE];
    int top = -1; 
    int choice, value;
    
    do {
        printMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                if (isFull(top)) {
                    printf("Stack overflow! Cannot push %d\n", value);
                } else {
                    printf("Enter value to push: ");
                    scanf("%d", &value);
                    push(stack, &top, value);
                    printf("%d pushed onto stack.\n", value);
                }
                break;
            case 2:
                if (isEmpty(top)) {
                    printf("Stack underflow! No elements to pop.\n");
                } else {
                    value = pop(stack, &top);
                    printf("%d popped from stack.\n", value);
                }
                break;
            case 3:
                if (isEmpty(top)) {
                    printf("Stack is empty. Nothing to print.\n");
                } else {
                    printf("Stack contents (top to bottom): ");
                    recursivePrint(stack, top);
                    printf("\n");
                }
                break;
            case 4:
                if (isEmpty(top)) {
                    printf("Stack is empty. Nothing to sort.\n");
                } else {
                    sortStack(stack, top);
                    printf("Stack sorted.\n");
                }
                break;
            case 0:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
        printf("\n");
    } while (choice != 0);
    
    return 0;
}

// Function to display the menu
void printMenu() {
    printf("Stack Operations Menu:\n");
    printf("1. Push\n");
    printf("2. Pop\n");
    printf("3. Print stack\n");
    printf("4. Sort stack\n");
    printf("0. Exit\n");
}

// Function to push an element onto the stack
void push(int stack[], int *top, int value) {
    stack[++(*top)] = value;
}

// Function to pop an element from the stack
int pop(int stack[], int *top) {
    return stack[(*top)--];
}

// Function to check if the stack is full
int isFull(int top) {
    return top >= MAX_SIZE - 1;
}

// Function to check if the stack is empty
int isEmpty(int top) {
    return top < 0;
}

// Recursive function to print the stack
void recursivePrint(int stack[], int top) {
    if (top == -1) {
        return;
    }
    printf("%d ", stack[top]);
    recursivePrint(stack, top - 1);
}

// Function to sort the stack using recursion
void sortStack(int stack[], int top) {
    if (top <= 0) {
        return;
    }
    
    int temp = pop(stack, &top);
    sortStack(stack, top);
    insertInSortedOrder(stack, &top, temp);
}

// Function to insert element in sorted order
void insertInSortedOrder(int stack[], int *top, int element) {
    if (isEmpty(*top) || stack[*top] <= element) {
        push(stack, top, element);
        return;
    }
    
    int temp = pop(stack, top);
    insertInSortedOrder(stack, top, element);
    push(stack, top, temp);
}