//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: multivariable
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_INPUT_SIZE 1000
#define MAX_NUM_VARIABLES 10
#define MAX_VARIABLE_NAME_LEN 10

typedef struct{
    char name[MAX_VARIABLE_NAME_LEN];
    char value[MAX_INPUT_SIZE];
}Variable;

int numVariables = 0;
Variable variables[MAX_NUM_VARIABLES];

void addVariable(char* name, char* value){
    if(numVariables >= MAX_NUM_VARIABLES){
        printf("Error: Maximum number of variables reached.\n");
        exit(1);
    }
    strncpy(variables[numVariables].name, name, MAX_VARIABLE_NAME_LEN);
    strncpy(variables[numVariables].value, value, MAX_INPUT_SIZE);
    numVariables++;
}

void printVariables(){
    printf("Variables:\n");
    for(int i=0; i<numVariables; i++){
        printf("%s = %s\n", variables[i].name, variables[i].value);
    }
}

int main(){
    char input[MAX_INPUT_SIZE];
    char* token = NULL;
    int numTokens = 0;
    char* delimiters = ",\n\r\t";

    printf("Enter input:\n");
    fgets(input, MAX_INPUT_SIZE, stdin);

    token = strtok(input, delimiters);
    while(token!= NULL){
        if(numTokens >= MAX_NUM_VARIABLES){
            printf("Error: Maximum number of variables reached.\n");
            exit(1);
        }
        addVariable(token, "");
        numTokens++;
        token = strtok(NULL, delimiters);
    }

    printf("Sanitized input:\n");
    for(int i=0; i<numTokens; i++){
        printf("%s = ", variables[i].name);
        if(strcmp(variables[i].value, "")!= 0){
            printf("%s\n", variables[i].value);
        }else{
            printf("(empty)\n");
        }
    }

    return 0;
}