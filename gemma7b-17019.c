//Gemma-7B DATASET v1.0 Category: Intrusion detection system ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    int i = 0;
    int suspicious_chars = 0;

    // Loop to read data from the input until a newline character is found
    while (1)
    {
        char c = getchar();

        // If the character is not a newline, add it to the buffer
        if (c != '\n')
        {
            buffer[i++] = c;
        }

        // If the character is a newline, check if the buffer contains suspicious characters
        else
        {
            // Check for suspicious characters, such as shell commands or passwords
            for (int j = 0; j < i; j++)
            {
                if (buffer[j] >= 'a' && buffer[j] <= 'z')
                {
                    suspicious_chars++;
                }
            }

            // If the number of suspicious characters exceeds a threshold, trigger an alarm
            if (suspicious_chars > 5)
            {
                printf("WARNING: Suspicious activity detected!\n");
                system("beep");
            }

            // Reset the buffer and suspicious character count
            i = 0;
            suspicious_chars = 0;
        }
    }

    return 0;
}