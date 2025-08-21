//Gemma-7B DATASET v1.0 Category: Benchmarking ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

int main()
{
    int a = 12, b = 3, c = 5, d = 7, e = 9;
    float f = 2.5, g = 4.8, h = 6.1, i = 8.3, j = 10.2;

    char str1[] = "This is a string", str2[] = "Another string";

    struct student
    {
        char name[20];
        int rollno;
        float marks;
    } student1 = {"John Doe", 1234, 90.5};

    switch (a)
    {
        case 1:
            printf("The value of a is 1\n");
            break;
        case 2:
            printf("The value of a is 2\n");
            break;
        default:
            printf("The value of a is not valid\n");
            break;
    }

    switch (b)
    {
        case 2:
            printf("The value of b is 2\n");
            break;
        case 3:
            printf("The value of b is 3\n");
            break;
        default:
            printf("The value of b is not valid\n");
            break;
    }

    printf("The sum of c and d is %d\n", c + d);

    printf("The product of e and f is %f\n", e * f);

    printf("The value of str1 is %s\n", str1);

    printf("The value of str2 is %s\n", str2);

    printf("The name of student1 is %s\n", student1.name);

    printf("The rollno of student1 is %d\n", student1.rollno);

    printf("The marks of student1 are %f\n", student1.marks);

    return 0;
}