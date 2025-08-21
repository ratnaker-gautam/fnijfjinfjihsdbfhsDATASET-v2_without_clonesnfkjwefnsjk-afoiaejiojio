//Falcon2-11B DATASET v1.0 Category: HTML beautifier ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to beautify the HTML
void beautifyHTML(char* input)
{
    int i, j;
    char* token,*buffer;
    token = strtok(input,"\n");

    // Initializing buffer
    buffer = (char*)malloc(1000 * sizeof(char));

    // Initializing index
    int index = 0;

    // Main loop
    while (token!= NULL)
    {
        // If new line or end of file
        if (token[strlen(token)-1] == '\n' || token[strlen(token)-1] == '\0')
        {
            // Write the buffer to the console
            printf("%s", buffer);

            // Clear the buffer
            strcpy(buffer, "");

            // Increment index
            index += strlen(token);

            // Next line
            token = strtok(NULL,"\n");

            // Reset index to 0
            index = 0;
        }
        // If tag
        else if (token[0] == '<')
        {
            // Write the token to the buffer
            strcat(buffer, token);

            // Increment index
            index += strlen(token);
        }
        // If tag closed
        else if (token[0] == '>')
        {
            // Write the token to the buffer
            strcat(buffer, token);

            // Increment index
            index += strlen(token);

            // Reset the token
            token = strtok(NULL,"\n");
        }
        // If not tag
        else
        {
            // Write the token to the buffer
            strcat(buffer, token);

            // Increment index
            index += strlen(token);
        }
    }
}

int main()
{
    char* html = "<html>\n"
        "<head>\n"
        "<title>Hello World!</title>\n"
        "</head>\n"
        "<body>\n"
        "<h1>Hello World!</h1>\n"
        "</body>\n"
        "</html>";

    printf("Unformatted HTML:\n%s\n", html);
    beautifyHTML(html);

    return 0;
}