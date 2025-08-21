//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

void reverseString(char* str)
{
    int i = 0, j = strlen(str) - 1;
    char temp;

    while (i < j)
    {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

void capitalizeString(char* str)
{
    int i = 0;

    while (str[i]!= '\0')
    {
        str[i] = toupper(str[i]);
        i++;
    }
}

void removeSpaces(char* str)
{
    int i = 0, j = 0;

    while (str[i]!= '\0')
    {
        if (!isspace(str[i]))
        {
            str[j] = str[i];
            j++;
        }
        i++;
    }
    str[j] = '\0';
}

int main()
{
    char input[MAX_LENGTH];

    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);

    reverseString(input);
    printf("Reversed string: %s\n", input);

    capitalizeString(input);
    printf("Capitalized string: %s\n", input);

    removeSpaces(input);
    printf("String without spaces: %s\n", input);

    return 0;
}