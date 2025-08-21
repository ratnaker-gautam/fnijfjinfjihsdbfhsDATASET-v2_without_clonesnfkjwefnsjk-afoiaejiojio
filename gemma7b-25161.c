//Gemma-7B DATASET v1.0 Category: Ebook reader ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    FILE* file = fopen("ebook.txt", "r");
    if (file == NULL)
    {
        return 1;
    }

    char buffer[1024];
    int i = 0;

    while (!feof(file))
    {
        int read_size = fread(buffer, 1, 1024, file);
        if (read_size > 0)
        {
            for (int j = 0; j < read_size; j++)
            {
                if (buffer[j] == 'A')
                {
                    printf("Found an A!\n");
                }
                else if (buffer[j] == 'B')
                {
                    printf("Found a B!\n");
                }
                else if (buffer[j] == 'C')
                {
                    printf("Found a C!\n");
                }
                else if (buffer[j] == 'D')
                {
                    printf("Found a D!\n");
                }
                else if (buffer[j] == 'E')
                {
                    printf("Found an E!\n");
                }
            }
        }

        i++;
    }

    fclose(file);

    return 0;
}