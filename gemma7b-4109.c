//Gemma-7B DATASET v1.0 Category: Data mining ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void main()
{
    // Define a struct to store customer data
    struct customer
    {
        char name[50];
        int age;
        float income;
    };

    // Create an array of customers
    struct customer customers[100];

    // Get the customer data from the file
    FILE *file = fopen("customers.txt", "r");
    if (file == NULL)
    {
        perror("Error opening file");
        exit(1);
    }

    // Read the customer data line by line
    char line[100];
    while (fgets(line, 100, file) != NULL)
    {
        // Parse the line to get the customer data
        char *name = strtok(line, ",");
        int age = atoi(strtok(name, ","));
        float income = atof(strtok(name, ","));

        // Create a new customer
        struct customer customer;
        strcpy(customer.name, name);
        customer.age = age;
        customer.income = income;

        // Add the customer to the array
        customers[customer.age] = customer;
    }

    // Close the file
    fclose(file);

    // Analyze the customer data
    int i = 0;
    for (i = 0; i < 100; i++)
    {
        // Print the customer data
        printf("%s, %d, %f\n", customers[i].name, customers[i].age, customers[i].income);
    }

    return 0;
}