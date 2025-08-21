//MISTRAL-7B DATASET v1.0 Category: Haunted House Simulator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10

typedef struct {
    int x, y;
} position;

typedef struct {
    char symbol;
    int isDoor;
} cell;

void print_maze(cell maze[WIDTH][HEIGHT]) {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", maze[j][i].symbol);
        }
        printf("\n");
    }
}

position random_position() {
    position pos;
    pos.x = rand() % WIDTH;
    pos.y = rand() % HEIGHT;
    return pos;
}

void create_maze(cell maze[WIDTH][HEIGHT]) {
    int i, j;
    position current, next;
    maze[WIDTH / 2][HEIGHT / 2].isDoor = 1;

    current.x = WIDTH / 2;
    current.y = HEIGHT / 2;

    while (1) {
        next.x = current.x + rand() % 3 - 1;
        next.y = current.y + rand() % 3 - 1;

        if (next.x < 0 || next.x >= WIDTH || next.y < 0 || next.y >= HEIGHT)
            continue;

        if (!maze[next.x][next.y].isDoor && maze[next.x][next.y].symbol == '#') {
            maze[current.x][current.y].symbol = ' ';
            maze[next.x][next.y].symbol = ' ';
            current = next;
        }

        if (!current.x || current.x == WIDTH - 1 || !current.y || current.y == HEIGHT - 1)
            break;
    }

    maze[current.x][current.y].symbol = 'E';
}

int main() {
    srand(time(NULL));
    cell maze[WIDTH][HEIGHT];

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            maze[i][j].symbol = '#';
            maze[i][j].isDoor = 0;
        }
    }

    create_maze(maze);
    print_maze(maze);

    position player = random_position();
    printf("\nYou are at (%d, %d)\n", player.x, player.y);

    while (1) {
        int dx, dy;
        printf("\nDirections: w a s d\n");
        scanf("%d%d", &dx, &dy);

        player.x += dx;
        player.y += dy;

        if (maze[player.x][player.y].isDoor) {
            printf("You found the exit! Congratulations!\n");
            break;
        }

        if (maze[player.x][player.y].symbol == '#') {
            printf("You hit a wall! Try another direction.\n");
            continue;
        }
    }

    return 0;
}