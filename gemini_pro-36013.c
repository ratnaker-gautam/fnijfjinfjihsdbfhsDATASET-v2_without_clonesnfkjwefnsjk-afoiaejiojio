//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: Linus Torvalds
/* C Space Invaders Game Clone
 * Linus Torvalds style
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>

#define WIDTH 80
#define HEIGHT 25

struct player {
	int x, y;
	int lives;
};

struct enemy {
	int x, y;
	int type;
};

struct game {
	struct player player;
	struct enemy enemies[100];
	int score;
	int level;
};

void init_game(struct game *g)
{
	g->player.x = WIDTH / 2;
	g->player.y = HEIGHT - 2;
	g->player.lives = 3;
	g->score = 0;
	g->level = 1;

	for (int i = 0; i < 100; i++) {
		g->enemies[i].x = rand() % WIDTH;
		g->enemies[i].y = rand() % HEIGHT;
		g->enemies[i].type = rand() % 3;
	}
}

void draw_game(struct game *g)
{
	system("clear");

	for (int y = 0; y < HEIGHT; y++) {
		for (int x = 0; x < WIDTH; x++) {
			if (x == g->player.x && y == g->player.y) {
				printf("P");
			} else {
				int found = 0;
				for (int i = 0; i < 100; i++) {
					if (x == g->enemies[i].x && y == g->enemies[i].y) {
						switch (g->enemies[i].type) {
							case 0:
								printf("A");
								break;
							case 1:
								printf("B");
								break;
							case 2:
								printf("C");
								break;
						}
						found = 1;
						break;
					}
				}
				if (!found) {
					printf(" ");
				}
			}
		}
		printf("\n");
	}

	printf("Score: %d\n", g->score);
	printf("Level: %d\n", g->level);
	printf("Lives: %d\n", g->player.lives);
}

void move_player(struct game *g, int dx)
{
	g->player.x += dx;
	if (g->player.x < 0) {
		g->player.x = 0;
	} else if (g->player.x >= WIDTH) {
		g->player.x = WIDTH - 1;
	}
}

void move_enemies(struct game *g)
{
	for (int i = 0; i < 100; i++) {
		g->enemies[i].y++;
		if (g->enemies[i].y >= HEIGHT) {
			g->enemies[i].y = 0;
			g->enemies[i].x = rand() % WIDTH;
		}
	}
}

int check_collisions(struct game *g)
{
	for (int i = 0; i < 100; i++) {
		if (g->enemies[i].x == g->player.x && g->enemies[i].y == g->player.y) {
			g->player.lives--;
			return 1;
		}
	}

	return 0;
}

int main()
{
	struct game g;

	init_game(&g);

	while (g.player.lives > 0) {
		draw_game(&g);

		int ch = getchar();

		switch (ch) {
			case 'a':
				move_player(&g, -1);
				break;
			case 'd':
				move_player(&g, 1);
				break;
			case ' ':
				// Shoot
				break;
		}

		move_enemies(&g);

		if (check_collisions(&g)) {
			// Player hit by enemy
			g.player.lives--;
		}

		g.score++;

		usleep(100000);
	}

	printf("Game over!\n");
	printf("Score: %d\n", g.score);

	return 0;
}