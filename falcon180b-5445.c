//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: genious
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LEN 1000

int main()
{
    char str[MAX_LEN];
    char delimiter = ',';
    char *token = NULL;
    int count = 0;

    printf("Enter a string with comma separated values: ");
    fgets(str, MAX_LEN, stdin);

    // Remove newline character from the input string
    str[strcspn(str, "\n")] = '\0';

    // Count the number of tokens in the input string
    token = strtok(str, ",");
    while (token!= NULL)
    {
        count++;
        token = strtok(NULL, ",");
    }

    // Allocate memory for the array of strings
    char **arr = malloc(count * sizeof(char*));
    if (arr == NULL)
    {
        printf("Memory allocation failed\n");
        exit(1);
    }

    // Parse the input string and store each token in the array
    count = 0;
    token = strtok(str, ",");
    while (token!= NULL)
    {
        arr[count] = strdup(token);
        count++;
        token = strtok(NULL, ",");
    }

    // Sort the array of strings in alphabetical order
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = i + 1; j < count; j++)
        {
            if (strcmp(arr[i], arr[j]) > 0)
            {
                char *temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }

    // Print the sorted array of strings
    printf("Sorted array of strings:\n");
    for (int i = 0; i < count; i++)
    {
        printf("%s\n", arr[i]);
    }

    // Free the memory allocated for the array of strings
    for (int i = 0; i < count; i++)
    {
        free(arr[i]);
    }
    free(arr);

    return 0;
}