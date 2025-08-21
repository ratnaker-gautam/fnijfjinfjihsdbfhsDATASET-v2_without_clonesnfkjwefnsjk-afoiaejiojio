//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: shocked
#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
#include<math.h>
#include<string.h>

#define MAX_SIZE 100

char expression[MAX_SIZE];
int top=-1;

void push(char c){
    if(top==MAX_SIZE-1){
        printf("\nStack Overflow!");
        exit(0);
    }
    else{
        top++;
        expression[top]=c;
    }
}

char pop(){
    if(top==-1){
        printf("\nStack Underflow!");
        exit(0);
    }
    else{
        char c=expression[top];
        top--;
        return c;
    }
}

void clear(){
    top=-1;
    strcpy(expression,"");
}

int is_operator(char c){
    if(c=='+' || c=='-' || c=='*' || c=='/' || c=='^'){
        return 1;
    }
    else{
        return 0;
    }
}

int is_digit(char c){
    if(c>=48 && c<=57){
        return 1;
    }
    else{
        return 0;
    }
}

int is_space(char c){
    if(c==' '){
        return 1;
    }
    else{
        return 0;
    }
}

int is_valid_operator(char c){
    if(c=='+' || c=='-' || c=='*' || c=='/'){
        return 1;
    }
    else if(c=='^'){
        return is_valid_operator(pop());
    }
    else{
        return 0;
    }
}

void display(){
    printf("\nExpression: %s",expression);
}

int main(){
    char c;
    int i=0;
    printf("\nEnter the expression: ");
    while((c=getchar())!='\n'){
        if(is_space(c)){
            expression[i]=' ';
            i++;
        }
        else if(is_digit(c)){
            expression[i]='0';
            i++;
        }
        else{
            push(c);
        }
    }
    expression[i]='\0';
    printf("\nExpression: %s",expression);
    clear();
    while((c=getchar())!=EOF){
        if(is_space(c)){
            if(top!=-1){
                push(' ');
            }
        }
        else if(is_digit(c)){
            push(c);
        }
        else{
            if(is_operator(c)){
                push(c);
            }
            else{
                printf("\nInvalid character!");
                exit(0);
            }
        }
    }
    while(top!=-1){
        if(is_operator(pop())){
            push(pop());
        }
        else{
            printf("\n%c",pop());
        }
    }
    printf("\nResult: %c",pop());
    return 0;
}