//Gemma-7B DATASET v1.0 Category: Database querying ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

void main()
{
    int n, i, j, k, flag = 0, count = 0;
    char **arr, query;

    // Allocate memory for the array
    arr = (char **)malloc(MAX * sizeof(char *));
    for (i = 0; i < MAX; i++)
        arr[i] = (char *)malloc(MAX * sizeof(char));

    // Get the number of students
    printf("Enter the number of students: ");
    scanf("%d", &n);

    // Get the student information
    for (i = 0; i < n; i++)
    {
        printf("Enter the student's name: ");
        scanf("%s", arr[i]);

        printf("Enter the student's marks: ");
        scanf("%d", &k);

        arr[i] = (char *)realloc(arr[i], k * sizeof(char));
        for (j = 0; j < k; j++)
            scanf("%c", &arr[i][j]);
    }

    // Get the query
    printf("Enter the query: ");
    scanf("%c", &query);

    // Search for the student
    for (i = 0; i < n; i++)
    {
        if (strcmp(arr[i], query) == 0)
        {
            flag = 1;
            count++;
            printf("Student %d: ", i + 1);
            printf("Marks: ");
            for (j = 0; j < k; j++)
                printf("%c ", arr[i][j]);
            printf("\n");
        }
    }

    // Print the results
    if (flag == 0)
        printf("No student found.\n");
    else
        printf("Total number of students found: %d\n", count);

    // Free the memory
    for (i = 0; i < MAX; i++)
        free(arr[i]);
    free(arr);

    return 0;
}