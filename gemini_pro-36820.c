//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10

enum direction {
	NORTH,
	EAST,
	SOUTH,
	WEST,
};

struct cell {
	int x;
	int y;
	int visited;
	int walls[4];
};

struct maze {
	struct cell cells[WIDTH][HEIGHT];
};

void print_maze(struct maze *maze) {
	for (int y = 0; y < HEIGHT; y++) {
		for (int x = 0; x < WIDTH; x++) {
			printf("+");
			if (maze->cells[x][y].walls[NORTH]) {
				printf("---");
			} else {
				printf("   ");
			}
		}
		printf("+\n");
		for (int x = 0; x < WIDTH; x++) {
			if (maze->cells[x][y].walls[WEST]) {
				printf("|   ");
			} else {
				printf("    ");
			}
		}
		printf("|\n");
	}
	printf("+");
	for (int x = 0; x < WIDTH; x++) {
		printf("---");
	}
	printf("+\n");
}

void generate_maze(struct maze *maze) {
	srand(time(NULL));
	for (int y = 0; y < HEIGHT; y++) {
		for (int x = 0; x < WIDTH; x++) {
			maze->cells[x][y].x = x;
			maze->cells[x][y].y = y;
			maze->cells[x][y].visited = 0;
			for (int i = 0; i < 4; i++) {
				maze->cells[x][y].walls[i] = 1;
			}
		}
	}

	int x = rand() % WIDTH;
	int y = rand() % HEIGHT;
	maze->cells[x][y].visited = 1;

	while (1) {
		int count = 0;
		for (int i = 0; i < 4; i++) {
			if (maze->cells[x][y].walls[i]) {
				count++;
			}
		}
		if (count == 4) {
			break;
		}

		int direction = rand() % 4;
		while (maze->cells[x][y].walls[direction] == 0) {
			direction = rand() % 4;
		}

		int next_x = x;
		int next_y = y;
		switch (direction) {
		case NORTH:
			next_y--;
			break;
		case EAST:
			next_x++;
			break;
		case SOUTH:
			next_y++;
			break;
		case WEST:
			next_x--;
			break;
		}

		if (next_x >= 0 && next_x < WIDTH && next_y >= 0 && next_y < HEIGHT && maze->cells[next_x][next_y].visited == 0) {
			maze->cells[x][y].walls[direction] = 0;
			maze->cells[next_x][next_y].walls[(direction + 2) % 4] = 0;
			x = next_x;
			y = next_y;
			maze->cells[x][y].visited = 1;
		}
	}
}

int main() {
	struct maze maze;
	generate_maze(&maze);
	print_maze(&maze);
	return 0;
}