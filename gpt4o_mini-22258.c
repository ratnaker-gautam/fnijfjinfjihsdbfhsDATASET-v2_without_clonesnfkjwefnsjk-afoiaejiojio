//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_NUM_LINES 100

// Structure to hold a function's information
typedef struct {
    char name[MAX_LINE_LENGTH];
    char returnType[MAX_LINE_LENGTH];
    char parameters[MAX_LINE_LENGTH];
} Function;

// Function prototypes
void parseLine(const char* line, Function* func);
void printFunctionDetails(const Function* func);
void cleanInput(char* str);

int main() {
    char lines[MAX_NUM_LINES][MAX_LINE_LENGTH];
    int lineCount = 0;

    printf("Enter C function definitions (type 'exit' to finish):\n");

    // Read function definitions from input
    while (lineCount < MAX_NUM_LINES) {
        fgets(lines[lineCount], MAX_LINE_LENGTH, stdin);
        cleanInput(lines[lineCount]);

        if (strcmp(lines[lineCount], "exit") == 0) {
            break;
        }
        
        lineCount++;
    }

    // Parse and print each function's details
    for (int i = 0; i < lineCount; i++) {
        Function func;
        parseLine(lines[i], &func);
        printFunctionDetails(&func);
    }

    return 0;
}

// Function to parse a single line of input
void parseLine(const char* line, Function* func) {
    char* returnTypeEnd = strstr(line, " ");
    if (returnTypeEnd) {
        strncpy(func->returnType, line, returnTypeEnd - line);
        func->returnType[returnTypeEnd - line] = '\0';

        char* nameStart = returnTypeEnd + 1;
        char* paramStart = strstr(nameStart, "(");
        if (paramStart) {
            strncpy(func->name, nameStart, paramStart - nameStart);
            func->name[paramStart - nameStart] = '\0';

            char* paramEnd = strchr(paramStart, ')');
            if (paramEnd) {
                strncpy(func->parameters, paramStart + 1, paramEnd - paramStart - 1);
                func->parameters[paramEnd - paramStart - 1] = '\0';
            } else {
                strcpy(func->parameters, "None");
            }
        } else {
            strcpy(func->name, "Unknown");
            strcpy(func->parameters, "None");
        }
    } else {
        strcpy(func->returnType, "Unknown");
        strcpy(func->name, "Unknown");
        strcpy(func->parameters, "None");
    }
}

// Function to print function details
void printFunctionDetails(const Function* func) {
    printf("Function Name: %s\n", func->name);
    printf("Return Type: %s\n", func->returnType);
    printf("Parameters: %s\n", func->parameters);
    printf("------------------------\n");
}

// Function to clean input string
void cleanInput(char* str) {
    str[strcspn(str, "\n")] = 0; // Remove newline character
}