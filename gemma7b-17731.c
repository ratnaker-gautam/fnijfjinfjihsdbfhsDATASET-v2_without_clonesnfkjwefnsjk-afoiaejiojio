//Gemma-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    srand(time(NULL));
    int num = rand() % 10;
    char fortune[20];

    switch (num)
    {
        case 0:
            fortune[0] = 'A';
            fortune[1] = 'L';
            fortune[2] = 'T';
            fortune[3] = 'E';
            fortune[4] = 'R';
            break;
        case 1:
            fortune[0] = 'F';
            fortune[1] = 'A';
            fortune[2] = 'C';
            fortune[3] = 'T';
            fortune[4] = 'U';
            break;
        case 2:
            fortune[0] = 'Y';
            fortune[1] = 'N';
            fortune[2] = 'A';
            fortune[3] = 'R';
            fortune[4] = 'O';
            break;
        case 3:
            fortune[0] = 'T';
            fortune[1] = 'H';
            fortune[2] = 'A';
            fortune[3] = 'C';
            fortune[4] = 'O';
            break;
        case 4:
            fortune[0] = 'B';
            fortune[1] = 'E';
            fortune[2] = 'S';
            fortune[3] = 'H';
            fortune[4] = 'A';
            break;
        case 5:
            fortune[0] = 'G';
            fortune[1] = 'O';
            fortune[2] = 'D';
            fortune[3] = 'R';
            fortune[4] = 'A';
            break;
        case 6:
            fortune[0] = 'M';
            fortune[1] = 'A';
            fortune[2] = 'Y';
            fortune[3] = 'S';
            fortune[4] = 'H';
            break;
        case 7:
            fortune[0] = 'C';
            fortune[1] = 'H';
            fortune[2] = 'A';
            fortune[3] = 'T';
            fortune[4] = 'R';
            break;
        case 8:
            fortune[0] = 'O';
            fortune[1] = 'P';
            fortune[2] = 'A';
            fortune[3] = 'R';
            fortune[4] = 'A';
            break;
        case 9:
            fortune[0] = 'H';
            fortune[1] = 'A';
            fortune[2] = 'T';
            fortune[3] = 'T';
            fortune[4] = 'R';
            break;
    }

    printf("Your fortune is: %s", fortune);

    return 0;
}