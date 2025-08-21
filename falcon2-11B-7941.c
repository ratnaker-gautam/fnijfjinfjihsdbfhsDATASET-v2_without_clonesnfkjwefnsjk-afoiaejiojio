//Falcon2-11B DATASET v1.0 Category: Syntax parsing ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 100

int main()
{
    char line[MAX_LINE_LENGTH];
    char token[MAX_LINE_LENGTH];
    char* temp;

    printf("Enter a string to parse:\n");
    fgets(line, MAX_LINE_LENGTH, stdin);
    line[strcspn(line, "\n")] = 0; // Remove trailing newline

    printf("Parsing...\n");
    int pos = 0;
    while (line[pos]!= '\0')
    {
        while (isalnum(line[pos]))
        {
            temp = line + pos;
            while (isalnum(*temp))
            {
                temp++;
            }
            strcpy(token, temp);
            token[strcspn(token, " ")] = 0; // Remove leading space
            printf("%s ", token);
            pos = temp - line;
        }
        while (isalpha(line[pos]))
        {
            temp = line + pos;
            while (isalpha(*temp))
            {
                temp++;
            }
            strcpy(token, temp);
            token[strcspn(token, " ")] = 0; // Remove leading space
            printf("%s ", token);
            pos = temp - line;
        }
        while (isdigit(line[pos]))
        {
            temp = line + pos;
            while (isdigit(*temp))
            {
                temp++;
            }
            strcpy(token, temp);
            token[strcspn(token, " ")] = 0; // Remove leading space
            printf("%s ", token);
            pos = temp - line;
        }
        while (isblank(line[pos]))
        {
            temp = line + pos;
            while (isblank(*temp))
            {
                temp++;
            }
            strcpy(token, temp);
            token[strcspn(token, " ")] = 0; // Remove leading space
            printf("%s ", token);
            pos = temp - line;
        }
    }
    printf("\n");
    return 0;
}