//Gemma-7B DATASET v1.0 Category: Ebook reader ; Style: retro
#include <stdio.h>
#include <string.h>

void draw_book(int x, int y);

int main()
{
    int x = 0, y = 0;
    char book_contents[200] = "Once upon a time, there was a..." ;

    while (x < 20)
    {
        draw_book(x, y);
        x++;
    }

    printf("%s", book_contents);

    return 0;
}

void draw_book(int x, int y)
{
    int i, j;

    for (i = 0; i < 5; i++)
    {
        for (j = 0; j < 10; j++)
        {
            if (x >= 0 && x < 20 && y >= 0 && y < 10)
            {
                if (x == 0 && y == 0)
                {
                    printf("+---+\n");
                }
                else if (x == 19 && y == 0)
                {
                    printf("+---+\n");
                }
                else
                {
                    printf(" ");
                }
            }
            else
            {
                printf(" ");
            }
        }
        printf("\n");
    }
}