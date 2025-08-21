//Gemma-7B DATASET v1.0 Category: Ebook reader ; Style: Alan Turing
#include <stdio.h>
#include <string.h>

int main()
{
    char input[1024];
    char current_state = 'A';
    int i = 0;

    printf("Enter a text: ");
    fgets(input, 1024, stdin);

    for (i = 0; input[i] != '\0'; i++)
    {
        switch (current_state)
        {
            case 'A':
                if (input[i] >= 'a' && input[i] <= 'z')
                {
                    current_state = 'B';
                    printf("Uppercase: ");
                }
                else if (input[i] >= 'A' && input[i] <= 'Z')
                {
                    current_state = 'C';
                    printf("Lowercase: ");
                }
                else
                {
                    current_state = 'D';
                    printf("Not a letter: ");
                }
                break;
            case 'B':
                if (input[i] >= 'a' && input[i] <= 'z')
                {
                    printf("Same: ");
                }
                else
                {
                    current_state = 'A';
                    printf("Uppercase: ");
                }
                break;
            case 'C':
                if (input[i] >= 'a' && input[i] <= 'z')
                {
                    printf("Same: ");
                }
                else
                {
                    current_state = 'A';
                    printf("Uppercase: ");
                }
                break;
            case 'D':
                printf("Same: ");
                current_state = 'A';
                break;
        }

        printf("%c ", input[i]);
    }

    printf("\n");

    return 0;
}