//Gemma-7B DATASET v1.0 Category: Ebook reader ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

void draw_cover(int x, int y);
void draw_book_contents(int x, int y);
void draw_page(int x, int y);

int main()
{
    int x = 0, y = 0;

    draw_cover(x, y);
    draw_book_contents(x, y);
    draw_page(x, y);

    return 0;
}

void draw_cover(int x, int y)
{
    for (int i = 0; i < 20; i++)
    {
        for (int j = 0; j < 30; j++)
        {
            if (i == 0 || i == 19 || j == 0 || j == 29)
            {
                printf("#");
            }
            else
            {
                printf(".");
            }
        }

        printf("\n");
    }
}

void draw_book_contents(int x, int y)
{
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            printf("%c", 'a' + i);
        }

        printf("\n");
    }
}

void draw_page(int x, int y)
{
    for (int i = 0; i < 20; i++)
    {
        for (int j = 0; j < 30; j++)
        {
            printf(".");
        }

        printf("\n");
    }
}