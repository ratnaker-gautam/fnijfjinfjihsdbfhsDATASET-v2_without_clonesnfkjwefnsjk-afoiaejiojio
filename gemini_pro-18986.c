//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL)
    {
        fprintf(stderr, "Error: could not open file %s\n", argv[1]);
        return 1;
    }

    fseek(fp, 0, SEEK_END);
    long file_size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    char *buffer = malloc(file_size + 1);
    if (buffer == NULL)
    {
        fprintf(stderr, "Error: could not allocate memory for buffer\n");
        fclose(fp);
        return 1;
    }

    fread(buffer, file_size, 1, fp);
    fclose(fp);

    int i, j, k, l, m, n;
    int state = 0;
    int indent_level = 0;
    char *output = malloc(file_size * 2 + 1);
    if (output == NULL)
    {
        fprintf(stderr, "Error: could not allocate memory for output\n");
        free(buffer);
        return 1;
    }

    for (i = 0, j = 0, k = 0; i < file_size; i++)
    {
        char c = buffer[i];

        switch (state)
        {
        case 0:  // Outside of a tag
            if (c == '<')
            {
                state = 1;
                output[j++] = c;
            }
            else if (c == ' ')
            {
                output[j++] = ' ';
            }
            else if (c == '\n')
            {
                output[j++] = '\n';
            }
            else
            {
                output[j++] = c;
            }
            break;

        case 1:  // Inside a tag
            if (c == '>')
            {
                state = 0;
                output[j++] = c;
            }
            else if (c == '/')
            {
                state = 2;
                output[j++] = c;
            }
            else if (c == ' ')
            {
                output[j++] = ' ';
            }
            else if (c == '\n')
            {
                output[j++] = '\n';
            }
            else
            {
                output[j++] = c;
            }
            break;

        case 2:  // Inside a closing tag
            if (c == '>')
            {
                state = 0;
                output[j++] = c;
                indent_level--;
            }
            else if (c == ' ')
            {
                output[j++] = ' ';
            }
            else if (c == '\n')
            {
                output[j++] = '\n';
            }
            else
            {
                output[j++] = c;
            }
            break;
        }
    }

    output[j] = '\0';

    for (i = 0, k = 0; i < j; i++)
    {
        char c = output[i];

        if (c == '<')
        {
            if (output[i + 1] == '/')
            {
                l = i + 1;
                while (l < j && output[l] != '>')
                {
                    l++;
                }
                if (l < j)
                {
                    m = l + 1;
                    while (m < j && output[m] != '\n')
                    {
                        m++;
                    }
                    n = m + 1;
                    while (n < j && output[n] != '\n')
                    {
                        n++;
                    }
                    if (n < j)
                    {
                        for (int p = 0; p < indent_level * 2; p++)
                        {
                            output[k++] = ' ';
                        }
                        k = n;
                    }
                }
            }
            else if (output[i + 1] == '!')
            {
                l = i + 1;
                while (l < j && output[l] != '>')
                {
                    l++;
                }
                if (l < j)
                {
                    k = l + 1;
                }
            }
            else
            {
                indent_level++;
                for (int p = 0; p < indent_level * 2; p++)
                {
                    output[k++] = ' ';
                }
            }
        }
        else if (c == '\n')
        {
            k++;
        }
        else
        {
            output[k++] = c;
        }
    }

    output[k] = '\0';

    printf("%s", output);

    free(buffer);
    free(output);

    return 0;
}