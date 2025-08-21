//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Max size for expression
#define MAX 100

// Stack structure for checking parentheses
typedef struct {
    char items[MAX];
    int top;
} Stack;

// Stack function definitions
void initStack(Stack *s) {
    s->top = -1;
}

int isFull(Stack *s) {
    return s->top == MAX - 1;
}

int isEmpty(Stack *s) {
    return s->top == -1;
}

void push(Stack *s, char item) {
    if (!isFull(s)) {
        s->items[++s->top] = item;
    } else {
        printf("Stack overflow!\n");
    }
}

char pop(Stack *s) {
    if (!isEmpty(s)) {
        return s->items[s->top--];
    } else {
        return '\0'; // Return null char if stack is empty
    }
}

char peek(Stack *s) {
    if (!isEmpty(s)) {
        return s->items[s->top];
    }
    return '\0';
}

// Function to check if provided character is an opening bracket
int isOpeningBracket(char c) {
    return c == '(' || c == '{' || c == '[';
}

// Function to check if provided character is a closing bracket
int isClosingBracket(char c) {
    return c == ')' || c == '}' || c == ']';
}

// Function to check if brackets are balanced
int areBracketsBalanced(const char *expression) {
    Stack s;
    initStack(&s);
    
    for (int i = 0; i < strlen(expression); i++) {
        char current = expression[i];

        // If it's an opening bracket, push onto stack
        if (isOpeningBracket(current)) {
            push(&s, current);
        }
        
        // If it's a closing bracket, check for matching opening bracket
        if (isClosingBracket(current)) {
            if (isEmpty(&s)) {
                return 0; // Unmatched closing bracket
            }
            char top = pop(&s);
            if ((current == ')' && top != '(') ||
                (current == '}' && top != '{') ||
                (current == ']' && top != '[')) {
                return 0; // Mismatched pair
            }
        }
    }
    
    // If stack is empty at the end, brackets are balanced!
    return isEmpty(&s);
}

int main() {
    char expression[MAX];

    printf("🎉 Welcome to the Bracket Balancer! 🎉\n");
    printf("Enter an expression to check for balanced parentheses:\n");
    
    if (fgets(expression, sizeof(expression), stdin) != NULL) {
        // Remove the trailing newline character from the input
        expression[strcspn(expression, "\n")] = 0;

        if (areBracketsBalanced(expression)) {
            printf("✅ Great News! The expression has balanced brackets!\n");
        } else {
            printf("❌ Oh no! The expression has unbalanced brackets!\n");
        }
    } else {
        printf("Error reading input. Please try again!\n");
    }

    return 0;
}