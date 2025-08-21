//Gemma-7B DATASET v1.0 Category: Robot movement control ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

int main()
{
    char robot_direction = 'N';
    int x_position = 0;
    int y_position = 0;

    while (1)
    {
        char input_command = getchar();

        switch (input_command)
        {
            case 'W':
                if (robot_direction == 'N')
                {
                    y_position++;
                }
                else if (robot_direction == 'S')
                {
                    y_position--;
                }
                break;

            case 'A':
                if (robot_direction == 'E')
                {
                    x_position--;
                }
                else if (robot_direction == 'W')
                {
                    x_position++;
                }
                break;

            case 'S':
                if (robot_direction == 'N')
                {
                    y_position--;
                }
                else if (robot_direction == 'S')
                {
                    y_position++;
                }
                break;

            case 'E':
                if (robot_direction == 'W')
                {
                    x_position++;
                }
                else if (robot_direction == 'E')
                {
                    x_position--;
                }
                break;

            case 'R':
                robot_direction = 'E';
                break;

            case 'L':
                robot_direction = 'W';
                break;

            default:
                break;
        }

        printf("Position: (%d, %d)\n", x_position, y_position);
    }

    return 0;
}