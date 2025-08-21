//Gemma-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    srand(time(NULL));
    int n = rand() % 10 + 1;
    int i, j, k, l;
    char c, d, e, f;

    switch (n)
    {
    case 1:
        c = 'A';
        d = 'H';
        e = 'N';
        f = 'T';
        break;
    case 2:
        c = 'B';
        d = 'I';
        e = 'O';
        f = 'U';
        break;
    case 3:
        c = 'C';
        d = 'J';
        e = 'P' ;
        f = 'Y';
        break;
    case 4:
        c = 'D';
        d = 'K' ;
        e = 'Q' ;
        f = 'Z';
        break;
    case 5:
        c = 'E';
        d = 'L' ;
        e = 'R' ;
        f = 'A' ;
        break;
    case 6:
        c = 'F' ;
        d = 'M' ;
        e = 'S' ;
        f = 'E' ;
        break;
    case 7:
        c = 'G' ;
        d = 'N' ;
        e = 'T' ;
        f = 'H' ;
        break;
    case 8:
        c = 'H' ;
        d = 'O' ;
        e = 'U' ;
        f = 'I' ;
        break;
    case 9:
        c = 'I' ;
        d = 'P' ;
        e = 'R' ;
        f = 'J' ;
        break;
    case 10:
        c = 'J' ;
        d = 'Q' ;
        e = 'T' ;
        f = 'K' ;
        break;
    }

    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            printf("%c ", c);
        }
        printf("\n");
    }

    printf("%c %c %c", d, e, f);

    return 0;
}