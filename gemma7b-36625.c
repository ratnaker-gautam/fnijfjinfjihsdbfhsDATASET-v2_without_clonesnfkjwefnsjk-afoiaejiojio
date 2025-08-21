//Gemma-7B DATASET v1.0 Category: Intrusion detection system ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    int i = 0;
    int flag = 0;
    char suspicious_string[] = "SECRET_STRING";

    // Listen for keystrokes
    while (1)
    {
        // Get the character from the keyboard
        char ch = getchar();

        // Check if the character is in the buffer
        if (ch != '\n')
        {
            buffer[i] = ch;
            i++;

            // Check if the buffer is full
            if (i == MAX_BUFFER_SIZE - 1)
            {
                // Reset the buffer
                i = 0;
            }

            // Check if the character is part of the suspicious string
            if (strstr(buffer, suspicious_string) != NULL)
            {
                flag = 1;
            }
        }

        // If the flag is 1, the suspicious string has been found
        if (flag)
        {
            system("alert.sh");
            flag = 0;
        }
    }

    return 0;
}