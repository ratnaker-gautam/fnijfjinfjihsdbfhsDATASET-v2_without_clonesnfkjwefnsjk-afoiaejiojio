//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Robot's movement commands
#define MOVE_FORWARD 'F'
#define MOVE_BACKWARD 'B'
#define TURN_LEFT 'L'
#define TURN_RIGHT 'R'
#define STOP 'S'

// Board dimensions
#define BOARD_WIDTH 10
#define BOARD_HEIGHT 10

// Robot's starting position
#define START_X 0
#define START_Y 0

// Random number generator seed
#define SEED time(NULL)

// Robot's current position
int x, y;

// Robot's current direction
char direction;

// Board
char board[BOARD_WIDTH][BOARD_HEIGHT];

// Function prototypes
void init_board();
void print_board();
void move_robot(char command);
int is_valid_move(char command);

int main()
{
    // Initialize the random number generator
    srand(SEED);

    // Initialize the board
    init_board();

    // Set the robot's starting position
    x = START_X;
    y = START_Y;

    // Set the robot's starting direction
    direction = 'N';

    // Main loop
    while (1)
    {
        // Print the board
        print_board();

        // Get a random movement command from the robot
        char command = MOVE_FORWARD + rand() % 4;

        // Check if the move is valid
        if (is_valid_move(command))
        {
            // Move the robot
            move_robot(command);
        }
        else
        {
            // If the move is invalid, stop the robot
            command = STOP;
        }

        // Check if the robot has reached the edge of the board
        if (x < 0 || x >= BOARD_WIDTH || y < 0 || y >= BOARD_HEIGHT)
        {
            // If the robot has reached the edge of the board, stop the robot
            command = STOP;
        }

        // Check if the robot has reached the goal
        if (x == BOARD_WIDTH - 1 && y == BOARD_HEIGHT - 1)
        {
            // If the robot has reached the goal, stop the robot
            command = STOP;
        }

        // Print the robot's current position and direction
        printf("Robot's position: (%d, %d)\n", x, y);
        printf("Robot's direction: %c\n", direction);

        // Check if the robot has stopped
        if (command == STOP)
        {
            // If the robot has stopped, break out of the loop
            break;
        }
    }

    return 0;
}

void init_board()
{
    // Initialize the board with empty spaces
    for (int i = 0; i < BOARD_WIDTH; i++)
    {
        for (int j = 0; j < BOARD_HEIGHT; j++)
        {
            board[i][j] = ' ';
        }
    }

    // Set the goal
    board[BOARD_WIDTH - 1][BOARD_HEIGHT - 1] = 'G';
}

void print_board()
{
    // Print the board
    for (int i = 0; i < BOARD_WIDTH; i++)
    {
        for (int j = 0; j < BOARD_HEIGHT; j++)
        {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

void move_robot(char command)
{
    // Move the robot forward
    if (command == MOVE_FORWARD)
    {
        switch (direction)
        {
        case 'N':
            y++;
            break;
        case 'S':
            y--;
            break;
        case 'E':
            x++;
            break;
        case 'W':
            x--;
            break;
        }
    }
    // Move the robot backward
    else if (command == MOVE_BACKWARD)
    {
        switch (direction)
        {
        case 'N':
            y--;
            break;
        case 'S':
            y++;
            break;
        case 'E':
            x--;
            break;
        case 'W':
            x++;
            break;
        }
    }
    // Turn the robot left
    else if (command == TURN_LEFT)
    {
        switch (direction)
        {
        case 'N':
            direction = 'W';
            break;
        case 'S':
            direction = 'E';
            break;
        case 'E':
            direction = 'N';
            break;
        case 'W':
            direction = 'S';
            break;
        }
    }
    // Turn the robot right
    else if (command == TURN_RIGHT)
    {
        switch (direction)
        {
        case 'N':
            direction = 'E';
            break;
        case 'S':
            direction = 'W';
            break;
        case 'E':
            direction = 'S';
            break;
        case 'W':
            direction = 'N';
            break;
        }
    }
}

int is_valid_move(char command)
{
    // Check if the move is valid
    switch (command)
    {
    case MOVE_FORWARD:
        switch (direction)
        {
        case 'N':
            return y + 1 < BOARD_HEIGHT;
        case 'S':
            return y - 1 >= 0;
        case 'E':
            return x + 1 < BOARD_WIDTH;
        case 'W':
            return x - 1 >= 0;
        }
    case MOVE_BACKWARD:
        switch (direction)
        {
        case 'N':
            return y - 1 >= 0;
        case 'S':
            return y + 1 < BOARD_HEIGHT;
        case 'E':
            return x - 1 >= 0;
        case 'W':
            return x + 1 < BOARD_WIDTH;
        }
    case TURN_LEFT:
        return 1;
    case TURN_RIGHT:
        return 1;
    }

    return 0;
}