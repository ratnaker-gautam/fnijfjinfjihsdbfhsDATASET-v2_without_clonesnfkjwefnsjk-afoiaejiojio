//Gemma-7B DATASET v1.0 Category: Drone Remote Control ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main()
{
    system("/dev/ttyUSB0");
    printf("C.R.Y.P.T.I.C M.A.N.A.G.E.R\n");
    char input[1024];
    int i = 0;

    while (1)
    {
        printf("Enter Command: ");
        fgets(input, 1024, stdin);

        if (strcmp(input, "EXIT") == 0)
        {
            break;
        }

        switch (i)
        {
            case 0:
                system("/home/pi/drone/takeoff");
                break;
            case 1:
                system("/home/pi/drone/land");
                break;
            case 2:
                system("/home/pi/drone/forward");
                break;
            case 3:
                system("/home/pi/drone/right");
                break;
            case 4:
                system("/home/pi/drone/left");
                break;
            case 5:
                system("/home/pi/drone/backward");
                break;
            default:
                printf("Invalid Command\n");
                break;
        }
    }

    return 0;
}