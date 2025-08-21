//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Cryptic
#include<stdio.h>
#include<math.h>
#include<stdlib.h>
#include<ctype.h>
#include<string.h>
#define MAX_SIZE 100

char input[MAX_SIZE];
int top=-1,choice;

void push(char c)
{
    if(top>=MAX_SIZE-1)
        printf("\nStack Overflow");
    else
    {
        top++;
        input[++top]=c;
    }
}

char pop()
{
    char c;
    if(top<0)
        printf("\nStack Underflow");
    else
    {
        c=input[top--];
        input[top+1]='\0';
    }
    return c;
}

void reverse(char str[])
{
    int i,j;
    char temp;
    for(i=0,j=strlen(str)-1;i<j;i++,j--)
    {
        temp=str[i];
        str[i]=str[j];
        str[j]=temp;
    }
}

int is_operator(char c)
{
    if(c=='+' || c=='-' || c=='*' || c=='/' || c=='^')
        return 1;
    else
        return 0;
}

int precedence(char c)
{
    if(c=='+' || c=='-')
        return 1;
    else if(c=='*' || c=='/')
        return 2;
    else if(c=='^')
        return 3;
}

int main()
{
    int i,j,num1,num2,result=0,flag;
    char operator;
    printf("\nEnter the expression : ");
    fgets(input,MAX_SIZE,stdin);
    for(i=0;input[i]!='\0';i++)
    {
        if(isalnum(input[i]))
            printf("%c",input[i]);
        else
        {
            switch(input[i])
            {
                case '+':
                case '-':
                case '*':
                case '/':
                case '^':
                    push(input[i]);
                    break;
                case '=':
                    operator=pop();
                    num2=pop();
                    num1=pop();
                    switch(operator)
                    {
                        case '+':
                            result=num1+num2;
                            break;
                        case '-':
                            result=num1-num2;
                            break;
                        case '*':
                            result=num1*num2;
                            break;
                        case '/':
                            if(num2!=0)
                                result=num1/num2;
                            else
                            {
                                printf("\nDivision by zero is not allowed");
                                exit(0);
                            }
                            break;
                        case '^':
                            result=pow(num1,num2);
                            break;
                    }
                    push(result);
                    break;
                case '\n':
                    flag=1;
                    break;
            }
        }
    }
    if(flag==0)
        printf("\n\nResult = %d",pop());
    else
        printf("\n\nInvalid Input");
    return 0;
}