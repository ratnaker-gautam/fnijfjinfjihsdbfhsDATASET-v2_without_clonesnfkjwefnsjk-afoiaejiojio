//Falcon-180B DATASET v1.0 Category: Syntax parsing ; Style: Sherlock Holmes
#include <stdio.h>

// Function to print a message in Sherlock Holmes style
void print_message(char *message) {
    printf("Sherlock Holmes: %s\n", message);
}

// Function to analyze a given string as C syntax
int analyze_syntax(char *input) {
    int balance = 0; // Balance for parentheses, brackets, and braces
    char *token;
    
    // Tokenize the input string
    token = strtok(input, " \t\r\n()[]{}");
    
    while (token!= NULL) {
        if (*token == '(' || *token == '[' || *token == '{') {
            balance++;
        } else if (*token == ')' || *token == ']' || *token == '}') {
            balance--;
        }
        
        if (balance < 0) {
            printf("Syntax error: Unbalanced parentheses, brackets, or braces.\n");
            return 1;
        }
        
        token = strtok(NULL, " \t\r\n()[]{}");
    }
    
    // Check if the balance is zero at the end of the input
    if (balance!= 0) {
        printf("Syntax error: Unbalanced parentheses, brackets, or braces.\n");
        return 1;
    }
    
    return 0;
}

int main() {
    char input[1000];
    
    // Prompt the user to enter a C code snippet
    printf("Enter a C code snippet (maximum 1000 characters):\n");
    fgets(input, sizeof(input), stdin);
    
    // Remove the newline character from the input
    input[strcspn(input, "\n")] = '\0';
    
    // Analyze the syntax of the input
    if (analyze_syntax(input)) {
        return 1;
    }
    
    // Syntax is correct, print a message in Sherlock Holmes style
    print_message("Elementary, my dear Watson! The syntax is correct.");
    
    return 0;
}