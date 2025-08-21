//Falcon2-11B DATASET v1.0 Category: Robot movement control ; Style: modular
#include <stdio.h>
#include <stdbool.h>

int main()
{
    bool is_moving = false;
    bool is_left = false;
    bool is_right = false;

    while(1)
    {
        printf("Enter your command: ");
        char command = getchar();

        switch(command)
        {
            case 'f':
                if(is_moving == false)
                {
                    is_moving = true;
                    printf("Robot is moving forward\n");
                }
                break;

            case 'b':
                if(is_moving == true)
                {
                    is_moving = false;
                    printf("Robot is moving backward\n");
                }
                break;

            case 'l':
                if(is_left == false)
                {
                    is_left = true;
                    printf("Robot is turning left\n");
                }
                break;

            case 'r':
                if(is_right == false)
                {
                    is_right = true;
                    printf("Robot is turning right\n");
                }
                break;

            default:
                printf("Invalid command\n");
                break;
        }
    }

    return 0;
}