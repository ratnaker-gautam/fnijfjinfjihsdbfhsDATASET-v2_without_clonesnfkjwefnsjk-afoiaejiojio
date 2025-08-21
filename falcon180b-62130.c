//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: standalone
#include<stdio.h>
#include<math.h>
#include<stdlib.h>
#include<ctype.h>
#include<string.h>
#define MAX_LEN 100

int main()
{
    char input[MAX_LEN];
    int i;
    double num1,num2;
    char operator;

    printf("Enter the expression: ");
    fgets(input,MAX_LEN,stdin);

    strcat(input," ");
    strcat(input,"+");

    //Removing spaces from the input expression
    for(i=0;input[i]!='\0';i++)
    {
        if(isspace(input[i]))
        {
            strcat(input,"+");
        }
        else
        {
            strcat(input," ");
        }
    }

    //Splitting the expression into tokens
    char *token = strtok(input," ");

    while(token!=NULL)
    {
        if(isdigit(token[0]))
        {
            num1 = atof(token);
        }
        else if(token[0]=='+' || token[0]=='-' || token[0]=='*' || token[0]=='/' || token[0]=='^')
        {
            operator = token[0];
        }
        else if(isalpha(token[0]))
        {
            if(token[0]=='s' && token[1]=='i' && token[2]=='n' && token[3]=='\0')
            {
                num1 = sin(num2);
            }
            else if(token[0]=='c' && token[1]=='o' && token[2]=='s' && token[3]=='\0')
            {
                num1 = cos(num2);
            }
            else if(token[0]=='t' && token[1]=='a' && token[2]=='n' && token[3]=='\0')
            {
                num1 = tan(num2);
            }
            else
            {
                printf("Invalid function!\n");
                exit(0);
            }
        }
        else
        {
            printf("Invalid character!\n");
            exit(0);
        }

        token = strtok(NULL," ");
    }

    printf("Result: %lf\n",num1);

    return 0;
}