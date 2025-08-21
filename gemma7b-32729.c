//Gemma-7B DATASET v1.0 Category: Log analysis ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char cLog[] = "LOG: ERROR - System crash at 12:34:56. User impact: Unknown\n"
                     "LOG: WARNING - Memory leak detected. Affected memory: 12 KB\n"
                     "LOG: INFO - Database connection established successfully.\n"
                     "LOG: DEBUG - System startup completed. Time: 00:01:00\n";

    // Analyze the C Log
    char *p = cLog;
    while (p)
    {
        // Extract log level
        char logLevel = *p++;
        switch (logLevel)
        {
            case 'E':
                printf("Error: ");
                break;
            case 'W':
                printf("Warning: ");
                break;
            case 'I':
                printf("Info: ");
                break;
            case 'D':
                printf("Debug: ");
                break;
            default:
                printf("Unknown log level: ");
                break;
        }

        // Extract message
        char *message = p;
        while (*p)
        {
            if (*p == '\n')
            {
                printf("%s\n", message);
                p++;
                break;
            }
            p++;
        }

        // Analyze next log entry
        printf("\n");
    }

    return 0;
}