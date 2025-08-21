//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 28
#define HEIGHT 18

typedef struct {
  int x, y;
} point;

typedef struct {
  point pos;
  int dir;
} player;

typedef struct {
  int x, y;
} ghost;

char maze[HEIGHT][WIDTH] = {
  "###########################",
  "#                          #",
  "#                          #",
  "#                          #",
  "#                          #",
  "#                          #",
  "#                          #",
  "#                          #",
  "###########################",
  "#                          #",
  "#        ##        ##        #",
  "#        ##        ##        #",
  "#                          #",
  "###########################",
  "#                          #",
  "#        ##        ##        #",
  "#        ##        ##        #",
  "#                          #"
};

player pac;
ghost ghosts[4];
int score = 0;
int lives = 3;
int level = 1;

void draw() {
  system("clear");
  printf("Pac-Man\n\n");
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (pac.pos.x == j && pac.pos.y == i) {
        printf("%c", 'o');
      } else if (ghosts[0].x == j && ghosts[0].y == i) {
        printf("%c", 'r');
      } else if (ghosts[1].x == j && ghosts[1].y == i) {
        printf("%c", 'g');
      } else if (ghosts[2].x == j && ghosts[2].y == i) {
        printf("%c", 'b');
      } else if (ghosts[3].x == j && ghosts[3].y == i) {
        printf("%c", 'y');
      } else if (maze[i][j] == '#') {
        printf("%c", '#');
      } else {
        printf("%c", '.');
      }
    }
    printf("\n");
  }
  printf("\nScore: %d\nLives: %d\nLevel: %d\n", score, lives, level);
}

void update() {
  pac.pos.x += pac.dir;
  if (pac.pos.x < 0) {
    pac.pos.x = WIDTH - 1;
  } else if (pac.pos.x >= WIDTH) {
    pac.pos.x = 0;
  }
  if (pac.pos.y < 0) {
    pac.pos.y = HEIGHT - 1;
  } else if (pac.pos.y >= HEIGHT) {
    pac.pos.y = 0;
  }

  for (int i = 0; i < 4; i++) {
    ghosts[i].x += rand() % 3 - 1;
    ghosts[i].y += rand() % 3 - 1;
    if (ghosts[i].x < 0) {
      ghosts[i].x = WIDTH - 1;
    } else if (ghosts[i].x >= WIDTH) {
      ghosts[i].x = 0;
    }
    if (ghosts[i].y < 0) {
      ghosts[i].y = HEIGHT - 1;
    } else if (ghosts[i].y >= HEIGHT) {
      ghosts[i].y = 0;
    }
    if (pac.pos.x == ghosts[i].x && pac.pos.y == ghosts[i].y) {
      lives--;
      if (lives == 0) {
        printf("Game over!\n");
        exit(0);
      }
    }
  }
}

int main() {
  pac.pos.x = 14;
  pac.pos.y = 9;
  pac.dir = 0;
  for (int i = 0; i < 4; i++) {
    ghosts[i].x = rand() % WIDTH;
    ghosts[i].y = rand() % HEIGHT;
  }

  struct termios term;
  tcgetattr(STDIN_FILENO, &term);
  term.c_lflag &= ~ICANON;
  tcsetattr(STDIN_FILENO, TCSANOW, &term);

  while (1) {
    draw();
    update();
    while (1) {
      char c = getchar();
      if (c == 'w' || c == 'a' || c == 's' || c == 'd') {
        pac.dir = (c == 'w') ? -1 : (c == 'a') ? -WIDTH : (c == 's') ? 1 : WIDTH;
        break;
      }
    }
  }

  return 0;
}