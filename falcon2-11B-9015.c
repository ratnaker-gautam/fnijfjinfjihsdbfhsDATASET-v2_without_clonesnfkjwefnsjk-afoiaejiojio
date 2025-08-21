//Falcon2-11B DATASET v1.0 Category: Electronic Voting System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <time.h>

int main(int argc, char *argv[]) {
    int choice;
    char ballot[20];
    srand(time(NULL));

    initscr();
    start_color();
    init_pair(1, COLOR_WHITE, COLOR_BLACK);
    init_pair(2, COLOR_BLUE, COLOR_BLACK);
    init_pair(3, COLOR_GREEN, COLOR_BLACK);
    init_pair(4, COLOR_RED, COLOR_BLACK);

    mvprintw(1, 1, "ELECTRONIC VOTING SYSTEM");
    mvprintw(2, 1, "---------------------------");
    mvprintw(3, 1, "1. Vote for Candidate A");
    mvprintw(4, 1, "2. Vote for Candidate B");
    mvprintw(5, 1, "3. Exit");

    mvprintw(6, 1, "Please enter your choice: ");

    choice = getch();

    switch (choice) {
        case KEY_LEFT:
            choice = 1;
            break;
        case KEY_RIGHT:
            choice = 2;
            break;
        case KEY_UP:
            choice = 3;
            break;
        default:
            break;
    }

    mvprintw(7, 1, "Choice: %d", choice);

    getch();

    if (choice == 1) {
        ballot[0] = 'A';
    } else if (choice == 2) {
        ballot[0] = 'B';
    } else if (choice == 3) {
        ballot[0] = '\0';
    } else {
        ballot[0] = 'X';
    }

    mvprintw(8, 1, "Your ballot is: ");
    mvprintw(9, 1, "%s", ballot);

    refresh();
    getch();
    endwin();
    return 0;
}