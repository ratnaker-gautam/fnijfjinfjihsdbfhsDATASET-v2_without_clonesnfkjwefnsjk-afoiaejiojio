//Gemma-7B DATASET v1.0 Category: Data mining ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

int main()
{
    // Define a structure to store customer data
    typedef struct customer
    {
        char name[50];
        int age;
        float income;
        char occupation[50];
    } customer;

    // Create an array of customers
    customer customers[100];

    // Populate the array with sample data
    for (int i = 0; i < 100; i++)
    {
        customers[i].name[0] = 'A' + i;
        customers[i].age = 20 + i;
        customers[i].income = 50000 + 1000 * i;
        customers[i].occupation[0] = 'A' + i;
    }

    // Calculate the average income of each customer occupation
    float average_income[50];
    for (int i = 0; i < 50; i++)
    {
        average_income[i] = 0;
    }
    for (int i = 0; i < 100; i++)
    {
        average_income[customers[i].occupation[0]] += customers[i].income;
    }

    // Print the average income of each customer occupation
    for (int i = 0; i < 50; i++)
    {
        if (average_income[i] > 0)
        {
            printf("Occupation: %c, Average Income: %.2f\n", i, average_income[i]);
        }
    }

    return 0;
}