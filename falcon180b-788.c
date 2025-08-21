//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Alan Turing
#include<stdio.h>
#include<math.h>
#include<stdlib.h>
#include<string.h>

int main(){
    char input[1000];
    int i=0,j=0,k=0;
    char *token;
    double num1,num2,result;
    printf("Enter the expression: ");
    fgets(input,1000,stdin);
    token = strtok(input," ");
    while(token!= NULL){
        if(strcmp(token,"+")==0){
            result = num1 + num2;
            printf("%.2lf + %.2lf = %.2lf\n",num1,num2,result);
            num1 = result;
        }
        else if(strcmp(token,"-")==0){
            result = num1 - num2;
            printf("%.2lf - %.2lf = %.2lf\n",num1,num2,result);
            num1 = result;
        }
        else if(strcmp(token,"*")==0){
            result = num1 * num2;
            printf("%.2lf * %.2lf = %.2lf\n",num1,num2,result);
            num1 = result;
        }
        else if(strcmp(token,"/")==0){
            if(num2!= 0){
                result = num1 / num2;
                printf("%.2lf / %.2lf = %.2lf\n",num1,num2,result);
                num1 = result;
            }
            else{
                printf("Division by zero is not allowed\n");
            }
        }
        else if(strcmp(token,"sin")==0){
            result = sin(num1);
            printf("sin of %.2lf = %.2lf\n",num1,result);
            num1 = result;
        }
        else if(strcmp(token,"cos")==0){
            result = cos(num1);
            printf("cos of %.2lf = %.2lf\n",num1,result);
            num1 = result;
        }
        else if(strcmp(token,"tan")==0){
            result = tan(num1);
            printf("tan of %.2lf = %.2lf\n",num1,result);
            num1 = result;
        }
        else if(strcmp(token,"log")==0){
            result = log(num1);
            printf("log of %.2lf = %.2lf\n",num1,result);
            num1 = result;
        }
        else if(strcmp(token,"sqrt")==0){
            result = sqrt(num1);
            printf("sqrt of %.2lf = %.2lf\n",num1,result);
            num1 = result;
        }
        else{
            printf("Invalid input\n");
        }
        token = strtok(NULL," ");
    }
    return 0;
}