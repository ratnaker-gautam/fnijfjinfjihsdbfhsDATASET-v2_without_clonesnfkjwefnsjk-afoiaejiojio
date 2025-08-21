//Gemma-7B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

void knight_moves(int x, int y)
{
    switch (x)
    {
        case 1:
            switch (y)
            {
                case 1:
                    printf("Knight moves northeast.\n");
                    break;
                case 2:
                    printf("Knight moves east.\n");
                    break;
                case 3:
                    printf("Knight moves southeast.\n");
                    break;
            }
            break;
        case 2:
            switch (y)
            {
                case 1:
                    printf("Knight moves north-east.\n");
                    break;
                case 2:
                    printf("Knight moves south-east.\n");
                    break;
                case 3:
                    printf("Knight moves south-west.\n");
                    break;
            }
            break;
        case 3:
            switch (y)
            {
                case 1:
                    printf("Knight moves north-west.\n");
                    break;
                case 2:
                    printf("Knight moves south-west.\n");
                    break;
                case 3:
                    printf("Knight moves southwest.\n");
                    break;
            }
            break;
    }
}

int main()
{
    knight_moves(2, 2);
    return 0;
}