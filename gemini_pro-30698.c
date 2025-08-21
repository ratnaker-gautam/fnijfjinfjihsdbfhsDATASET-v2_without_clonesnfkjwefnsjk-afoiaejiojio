//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 28
#define HEIGHT 31

enum direction {UP, RIGHT, DOWN, LEFT};

struct pacman {
	int x, y;
	enum direction dir;
};

struct ghost {
	int x, y;
	enum direction dir;
	int speed;
};

char map[HEIGHT][WIDTH] = {
	"##############################",
	"#..............##..............#",
	"#.####.####.##.##.####.####.#",
	"#....#....#..#..#....#....#.#",
	"###..#####..#..#..#####..###",
	"#....#....#..#..#....#....#.#",
	"#.####.##.##.##.##.##.####.#",
	"#............................#",
	"###.###.######.######.###.###",
	"....#.....#....#.....#....#",
	"..##.###.#....#....#.###.##..",
	"..#..#..#......##......#..#..#",
	"..#..#..#......##......#..#..#",
	"####.###.######.######.###.####",
	"....#.....#....#.....#....#",
	"..##.###.#....#....#.###.##..",
	"..#..#..#......##......#..#..#",
	"..#..#..#......##......#..#..#",
	"###.###.######.######.###.###",
	"....#.....#....#.....#....#",
	"..##.###.#....#....#.###.##..",
	"..#..#..#......##......#..#..#",
	"..#..#..#......##......#..#..#",
	"###.###.######.######.###.###",
	"#....#....#....#....#....#.#",
	"#.####.##.##.##.##.##.####.#",
	"#............................#",
	"##############################"
};

struct pacman pacman = {14, 18, RIGHT};
struct ghost ghosts[4] = {
	{12, 16, RIGHT, 2},
	{16, 16, LEFT, 2},
	{14, 14, UP, 1},
	{14, 18, DOWN, 1}
};

void draw() {
	for (int i = 0; i < HEIGHT; i++) {
		for (int j = 0; j < WIDTH; j++) {
			switch (map[i][j]) {
				case '#':
					printf("##");
					break;
				case '.':
					printf("  ");
					break;
				case 'P':
					printf("() ");
					break;
				case 'G':
					printf("() ");
					break;
			}
		}
		printf("\n");
	}
}

void update() {
	// Update pacman
	switch (pacman.dir) {
		case UP:
			pacman.y--;
			if (map[pacman.y][pacman.x] == '#') {
				pacman.y++;
			}
			break;
		case RIGHT:
			pacman.x++;
			if (map[pacman.y][pacman.x] == '#') {
				pacman.x--;
			}
			break;
		case DOWN:
			pacman.y++;
			if (map[pacman.y][pacman.x] == '#') {
				pacman.y--;
			}
			break;
		case LEFT:
			pacman.x--;
			if (map[pacman.y][pacman.x] == '#') {
				pacman.x++;
			}
			break;
	}

	// Update ghosts
	for (int i = 0; i < 4; i++) {
		switch (ghosts[i].dir) {
			case UP:
				ghosts[i].y--;
				if (map[ghosts[i].y][ghosts[i].x] == '#') {
					ghosts[i].y++;
				}
				break;
			case RIGHT:
				ghosts[i].x++;
				if (map[ghosts[i].y][ghosts[i].x] == '#') {
					ghosts[i].x--;
				}
				break;
			case DOWN:
				ghosts[i].y++;
				if (map[ghosts[i].y][ghosts[i].x] == '#') {
					ghosts[i].y--;
				}
				break;
			case LEFT:
				ghosts[i].x--;
				if (map[ghosts[i].y][ghosts[i].x] == '#') {
					ghosts[i].x++;
				}
				break;
		}
	}

	// Check for collisions
	for (int i = 0; i < 4; i++) {
		if (pacman.x == ghosts[i].x && pacman.y == ghosts[i].y) {
			printf("Game over!\n");
			exit(0);
		}
	}
}

void input() {
	char c = getchar();
	switch (c) {
		case 'w':
			pacman.dir = UP;
			break;
		case 'd':
			pacman.dir = RIGHT;
			break;
		case 's':
			pacman.dir = DOWN;
			break;
		case 'a':
			pacman.dir = LEFT;
			break;
	}
}

int main() {
	while (1) {
		draw();
		update();
		input();
	}
	return 0;
}