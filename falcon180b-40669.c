//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: beginner-friendly
#include<stdio.h>
#include<math.h>

int main(){
    int choice;
    double num1, num2, result;

    printf("Enter 1 for Addition\nEnter 2 for Subtraction\nEnter 3 for Multiplication\nEnter 4 for Division\nEnter 5 for Square Root\nEnter 6 for Power\n");
    scanf("%d",&choice);

    switch(choice){
        case 1:
            printf("Enter two numbers: ");
            scanf("%lf %lf",&num1,&num2);
            result = num1 + num2;
            printf("Result: %lf",result);
            break;
        case 2:
            printf("Enter two numbers: ");
            scanf("%lf %lf",&num1,&num2);
            result = num1 - num2;
            printf("Result: %lf",result);
            break;
        case 3:
            printf("Enter two numbers: ");
            scanf("%lf %lf",&num1,&num2);
            result = num1 * num2;
            printf("Result: %lf",result);
            break;
        case 4:
            printf("Enter two numbers: ");
            scanf("%lf %lf",&num1,&num2);
            if(num2 == 0){
                printf("Cannot divide by zero");
            }else{
                result = num1 / num2;
                printf("Result: %lf",result);
            }
            break;
        case 5:
            printf("Enter a number: ");
            scanf("%lf",&num1);
            result = sqrt(num1);
            printf("Result: %lf",result);
            break;
        case 6:
            printf("Enter base and exponent: ");
            scanf("%lf %lf",&num1,&num2);
            result = pow(num1,num2);
            printf("Result: %lf",result);
            break;
        default:
            printf("Invalid choice");
    }

    return 0;
}