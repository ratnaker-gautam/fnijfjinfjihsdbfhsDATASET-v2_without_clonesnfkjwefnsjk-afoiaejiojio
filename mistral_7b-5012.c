//MISTRAL-7B DATASET v1.0 Category: Recursive ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

char stack[MAX][10];
int top = -1;

void reverse_string(char str[]) {
    if (strlen(str) == 0) {
        printf("String is empty!\n");
        return;
    }

    char top_char = str[0];
    int len = strlen(str) - 1;

    // Recursive call and push the top character to stack
    reverse_string(&(str[1]));
    push(top_char);

    // Print the top character after recursion is completed
    printf("%c", top_char);

    // If the string length is odd, print the middle character
    if (strlen(str) % 2 != 0)
        printf("%c", str[len / 2]);
}

void push(char ch) {
    if (top >= MAX - 1) {
        printf("Stack Overflow!\n");
        exit(EXIT_FAILURE);
    }
    strcpy(stack[++top], &ch);
}

int main() {
    char str[MAX];

    printf("Enter a string: ");
    scanf("%s", str);

    // Call the recursive function to reverse the string
    reverse_string(str);

    printf("\nReversed String: ");

    // Pop the characters from the stack and print them
    for (int i = top; i >= 0; i--) {
        printf("%s", stack[i]);
    }

    return 0;
}