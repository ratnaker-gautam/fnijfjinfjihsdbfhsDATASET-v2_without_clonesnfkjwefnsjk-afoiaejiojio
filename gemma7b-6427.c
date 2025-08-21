//Gemma-7B DATASET v1.0 Category: System administration ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    int i = 0, j = 1, k = 2, l = 3, m = 4, n = 5;
    char a[20] = "Hello, world!";
    struct person
    {
        char name[20];
        int age;
    } p[5] =
    {
        {"John Doe", 30},
        {"Jane Doe", 25},
        {"Peter Pan", 12},
        {"Mary Poppins", 22},
        {"The Cat in the Hat", 40}
    };

    switch (i)
    {
        case 0:
            printf("The value of i is 0.\n");
            break;
        case 1:
            printf("The value of i is 1.\n");
            break;
        default:
            printf("The value of i is not valid.\n");
    }

    switch (j)
    {
        case 1:
            printf("The value of j is 1.\n");
            break;
        case 2:
            printf("The value of j is 2.\n");
            break;
        case 3:
            printf("The value of j is 3.\n");
            break;
        default:
            printf("The value of j is not valid.\n");
    }

    printf("The value of a is: %s\n", a);
    printf("The name of the first person is: %s\n", p[0].name);
    printf("The age of the first person is: %d\n", p[0].age);

    return 0;
}