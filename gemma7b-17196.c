//Gemma-7B DATASET v1.0 Category: Data mining ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024

int main()
{
    char **data = NULL;
    int num_records = 0;
    char query[MAX_SIZE];

    // Allocate memory for the data
    data = (char **)malloc(MAX_SIZE * sizeof(char *));
    if (data == NULL)
    {
        printf("Error allocating memory");
        exit(1);
    }

    // Read the data
    read_data(data, &num_records);

    // Print the data
    print_data(data, num_records);

    // Query the data
    printf("Enter your query: ");
    scanf("%s", query);

    // Execute the query
    execute_query(data, num_records, query);

    // Free the memory
    free(data);

    return 0;
}

void read_data(char **data, int *num_records)
{
    // Read the number of records
    printf("Enter the number of records: ");
    scanf("%d", num_records);

    // Allocate memory for the data
    data = (char **)malloc(*num_records * sizeof(char *));
    if (data == NULL)
    {
        printf("Error allocating memory");
        exit(1);
    }

    // Read the data records
    for (int i = 0; i < *num_records; i++)
    {
        printf("Enter the data record: ");
        scanf("%s", data[i]);
    }
}

void print_data(char **data, int num_records)
{
    // Print the data records
    for (int i = 0; i < num_records; i++)
    {
        printf("Data record: %s\n", data[i]);
    }
}

void execute_query(char **data, int num_records, char *query)
{
    // Execute the query
    for (int i = 0; i < num_records; i++)
    {
        if (strstr(data[i], query) != NULL)
        {
            printf("Data record: %s\n", data[i]);
        }
    }
}