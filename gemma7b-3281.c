//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: real-life
#include <stdio.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    int i = 0;
    int line_num = 1;

    printf("Enter a C program:\n");

    // Get the program from the user
    while (1)
    {
        char ch = getchar();

        // If the user has entered the end-of-line character, break from the loop
        if (ch == '\n')
            break;

        // Append the character to the buffer
        buffer[i++] = ch;
    }

    // Terminate the null terminator
    buffer[i] = '\0';

    // Format the program into a C HTML file
    FILE *fp = fopen("beautified.html", "w");
    fprintf(fp, "<html>\n");
    fprintf(fp, "<head>\n");
    fprintf(fp, "<title>Beautified C Program</title>\n");
    fprintf(fp, "</head>\n");
    fprintf(fp, "<body>\n");
    fprintf(fp, "<h1>C Program:</h1>\n");
    fprintf(fp, "<pre>\n");
    fprintf(fp, "%s", buffer);
    fprintf(fp, "</pre>\n");
    fprintf(fp, "</body>\n");
    fprintf(fp, "</html>\n");

    fclose(fp);

    printf("Your C program has been beautified into a HTML file.\n");
    printf("The file is named: beautified.html\n");

    return 0;
}