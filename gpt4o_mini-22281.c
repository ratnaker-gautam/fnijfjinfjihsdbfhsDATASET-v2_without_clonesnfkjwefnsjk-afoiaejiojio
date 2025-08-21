//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: asynchronous
#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define PACMAN 'P'
#define GHOST 'G'
#define FOOD '.'
#define EMPTY ' '

typedef struct {
    int x, y;
} Position;

void init();
void draw(Position pacman, Position ghost, int foodCount);
void updatePosition(Position *p, char direction);
int isCollision(Position p1, Position p2);
void generateFood(int *foodCount);

int main() {
    init();

    Position pacman = {1, 1};
    Position ghost = {WIDTH - 2, HEIGHT - 2};
    int foodCount = 0;
    char ch;
    
    while (1) {
        clear();
        draw(pacman, ghost, foodCount);
        refresh();

        if (foodCount == (WIDTH * HEIGHT) / 4) {
            break; // Win condition
        }

        // Non-blocking input
        halfdelay(1);
        ch = getch();

        if (ch == 'q') {
            break; // Quit the game
        } else if (ch == KEY_UP) {
            updatePosition(&pacman, 'w');
        } else if (ch == KEY_DOWN) {
            updatePosition(&pacman, 's');
        } else if (ch == KEY_LEFT) {
            updatePosition(&pacman, 'a');
        } else if (ch == KEY_RIGHT) {
            updatePosition(&pacman, 'd');
        }

        // Move ghost randomly
        int direction = rand() % 4;
        if (direction == 0) updatePosition(&ghost, 'w');
        if (direction == 1) updatePosition(&ghost, 's');
        if (direction == 2) updatePosition(&ghost, 'a');
        if (direction == 3) updatePosition(&ghost, 'd');

        // Check for collisions
        if (isCollision(pacman, ghost)) {
            break; // End the game if Pac-Man collides with the ghost
        }

        generateFood(&foodCount);
    }

    endwin();
    printf("Game Over\n");
    return 0;
}

void init() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    srand(time(NULL));
}

void draw(Position pacman, Position ghost, int foodCount) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == pacman.x && y == pacman.y) {
                addch(PACMAN);
            } else if (x == ghost.x && y == ghost.y) {
                addch(GHOST);
            } else {
                addch(FOOD);  // Draw food in empty spots
            }
        }
        addch('\n');
    }

    mvprintw(HEIGHT, 0, "Food collected: %d", foodCount);
}

void updatePosition(Position *p, char direction) {
    if (direction == 'w' && p->y > 0) p->y--;
    if (direction == 's' && p->y < HEIGHT - 1) p->y++;
    if (direction == 'a' && p->x > 0) p->x--;
    if (direction == 'd' && p->x < WIDTH - 1) p->x++;
}

int isCollision(Position p1, Position p2) {
    return p1.x == p2.x && p1.y == p2.y;
}

void generateFood(int *foodCount) {
    static Position foodPositions[WIDTH * HEIGHT] = {0};
    static int initialized = 0;

    if (!initialized) { // Initialize food positions on first call
        for (int i = 0; i < WIDTH * HEIGHT; i++) {
            foodPositions[i].x = i % WIDTH;
            foodPositions[i].y = i / WIDTH;
        }
        initialized = 1;
    }

    for (int i = 0; i < *foodCount; i++) {
        foodPositions[i].x = rand() % WIDTH;
        foodPositions[i].y = rand() % HEIGHT;
    }

    *foodCount += 1; // Simulate food collection
}