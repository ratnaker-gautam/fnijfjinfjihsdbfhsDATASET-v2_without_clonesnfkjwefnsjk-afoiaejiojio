//Falcon2-11B DATASET v1.0 Category: Image to ASCII art converter ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void convert_image_to_ascii(char *image_path)
{
    FILE *fp = fopen(image_path, "r");
    if (!fp)
    {
        printf("Error opening file: %s\n", image_path);
        return;
    }

    char ch;
    char ascii_art[100][100];
    int i = 0, j = 0;

    while (!feof(fp))
    {
        ch = fgetc(fp);
        if (ch == '\n')
        {
            i++;
            j = 0;
            ascii_art[i][j] = '\0';
        }
        else
        {
            ascii_art[i][j] = ch;
            j++;
        }
    }

    fclose(fp);

    for (int k = 0; k < i; k++)
    {
        for (int l = 0; l < j; l++)
        {
            printf("%c", ascii_art[k][l]);
        }
        printf("\n");
    }
}

int main()
{
    char image_path[] = "path_to_your_image.png";
    convert_image_to_ascii(image_path);
    return 0;
}