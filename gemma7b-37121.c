//Gemma-7B DATASET v1.0 Category: Text processing ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE] = "";
    int index = 0;
    int state = 0;

    while (1)
    {
        char character = getchar();

        switch (state)
        {
            case 0:
                if (character == 'a')
                {
                    state = 1;
                    buffer[index++] = character;
                }
                else if (character == 'b')
                {
                    state = 2;
                    buffer[index++] = character;
                }
                else if (character == '\n')
                {
                    state = 0;
                    buffer[index++] = '\0';
                    printf("%s", buffer);
                }
                else
                {
                    state = 0;
                }
                break;

            case 1:
                if (character == 'a')
                {
                    state = 1;
                    buffer[index++] = character;
                }
                else if (character == 'b')
                {
                    state = 2;
                    buffer[index++] = character;
                }
                else if (character == '\n')
                {
                    state = 0;
                    buffer[index++] = '\0';
                    printf("%s", buffer);
                }
                else
                {
                    state = 0;
                }
                break;

            case 2:
                if (character == 'a')
                {
                    state = 1;
                    buffer[index++] = character;
                }
                else if (character == 'b')
                {
                    state = 2;
                    buffer[index++] = character;
                }
                else if (character == '\n')
                {
                    state = 0;
                    buffer[index++] = '\0';
                    printf("%s", buffer);
                }
                else
                {
                    state = 0;
                }
                break;
        }
    }

    return 0;
}