//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_MOVES 100
#define MOVE_LENGTH 50

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    char moves[MAX_MOVES][MOVE_LENGTH];
    int moveCount;
} MoveHistory;

void initialize_position(Position *robot) {
    robot->x = 0;
    robot->y = 0;
}

void display_position(Position *robot) {
    printf("The current position of the robot is (%d, %d)\n", robot->x, robot->y);
}

void record_move(MoveHistory *history, const char *move) {
    if (history->moveCount < MAX_MOVES) {
        strncpy(history->moves[history->moveCount], move, MOVE_LENGTH);
        history->moveCount++;
    } else {
        printf("Move history is full, cannot record any more moves!\n");
    }
}

void move_robot(Position *robot, MoveHistory *history, const char *direction) {
    if (strcmp(direction, "north") == 0) {
        robot->y++;
        record_move(history, "Moved north");
    } else if (strcmp(direction, "south") == 0) {
        robot->y--;
        record_move(history, "Moved south");
    } else if (strcmp(direction, "east") == 0) {
        robot->x++;
        record_move(history, "Moved east");
    } else if (strcmp(direction, "west") == 0) {
        robot->x--;
        record_move(history, "Moved west");
    } else {
        printf("Invalid direction. Please choose north, south, east, or west.\n");
        return;
    }
    display_position(robot);
}

void display_move_history(MoveHistory *history) {
    printf("The history of moves is as follows:\n");
    for (int i = 0; i < history->moveCount; i++) {
        printf("%d: %s\n", i + 1, history->moves[i]);
    }
}

int main() {
    Position robot;
    MoveHistory history;
    history.moveCount = 0;

    initialize_position(&robot);
    printf("Ah, the game is afoot! Our mechanical assistant is ready to embark on a journey through the streets of London.\n");

    char command[MOVE_LENGTH];
    
    while (1) {
        printf("Enter a direction to move (north, south, east, west) or type 'history' to see moves, or 'exit' to quit: ");
        fgets(command, MOVE_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0;  // Removing newline from the end of input

        if (strcmp(command, "exit") == 0) {
            printf("Exiting the grand parade of moves. Farewell!\n");
            break;
        } else if (strcmp(command, "history") == 0) {
            display_move_history(&history);
        } else {
            move_robot(&robot, &history, command);
        }
    }

    return 0;
}