//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <termios.h>
#include <unistd.h>

#define MAP_WIDTH 28
#define MAP_HEIGHT 31
#define PACMAN_SPEED 50000

char map[MAP_HEIGHT][MAP_WIDTH] = {
  "#############################",
  "#                            #",
  "#                            #",
  "#                            #",
  "#                            #",
  "#      ######      #####     #",
  "#      #        #      #     #",
  "#      #        #      #     #",
  "#      #        #      #     #",
  "#      ######      #####     #",
  "#                            #",
  "#    ###################    #",
  "#    #                    #    #",
  "#    #                    #    #",
  "#    #                    #    #",
  "#    #                    #    #",
  "#    ###################    #",
  "#                            #",
  "#      ######      #####     #",
  "#      #        #      #     #",
  "#      #        #      #     #",
  "#      #        #      #     #",
  "#      ######      #####     #",
  "#                            #",
  "#                            #",
  "#                            #",
  "#                            #",
  "#                            #",
  "#############################"
};

struct Pacman {
  int x;
  int y;
  int direction;
  int speed;
};

struct Ghost {
  int x;
  int y;
  int direction;
  int speed;
};

struct Game {
  struct Pacman pacman;
  struct Ghost ghosts[4];
  int score;
  int lives;
};

void initGame(struct Game *game) {
  game->pacman.x = 14;
  game->pacman.y = 15;
  game->pacman.direction = 0;
  game->pacman.speed = PACMAN_SPEED;

  for (int i = 0; i < 4; i++) {
    game->ghosts[i].x = 14;
    game->ghosts[i].y = 15;
    game->ghosts[i].direction = 0;
    game->ghosts[i].speed = PACMAN_SPEED / 2;
  }

  game->score = 0;
  game->lives = 3;
}

void drawMap(struct Game *game) {
  for (int i = 0; i < MAP_HEIGHT; i++) {
    for (int j = 0; j < MAP_WIDTH; j++) {
      if (game->pacman.x == j && game->pacman.y == i) {
        printf("O");
      } else if (game->ghosts[0].x == j && game->ghosts[0].y == i) {
        printf("G");
      } else if (game->ghosts[1].x == j && game->ghosts[1].y == i) {
        printf("G");
      } else if (game->ghosts[2].x == j && game->ghosts[2].y == i) {
        printf("G");
      } else if (game->ghosts[3].x == j && game->ghosts[3].y == i) {
        printf("G");
      } else {
        printf("%c", map[i][j]);
      }
    }
    printf("\n");
  }
}

void movePacman(struct Game *game, int direction) {
  if (direction == 0) {
    game->pacman.y--;
  } else if (direction == 1) {
    game->pacman.x++;
  } else if (direction == 2) {
    game->pacman.y++;
  } else if (direction == 3) {
    game->pacman.x--;
  }

  if (game->pacman.x < 0) {
    game->pacman.x = MAP_WIDTH - 1;
  } else if (game->pacman.x > MAP_WIDTH - 1) {
    game->pacman.x = 0;
  }

  if (game->pacman.y < 0) {
    game->pacman.y = MAP_HEIGHT - 1;
  } else if (game->pacman.y > MAP_HEIGHT - 1) {
    game->pacman.y = 0;
  }
}

void moveGhosts(struct Game *game) {
  for (int i = 0; i < 4; i++) {
    int direction = rand() % 4;

    if (direction == 0) {
      game->ghosts[i].y--;
    } else if (direction == 1) {
      game->ghosts[i].x++;
    } else if (direction == 2) {
      game->ghosts[i].y++;
    } else if (direction == 3) {
      game->ghosts[i].x--;
    }

    if (game->ghosts[i].x < 0) {
      game->ghosts[i].x = MAP_WIDTH - 1;
    } else if (game->ghosts[i].x > MAP_WIDTH - 1) {
      game->ghosts[i].x = 0;
    }

    if (game->ghosts[i].y < 0) {
      game->ghosts[i].y = MAP_HEIGHT - 1;
    } else if (game->ghosts[i].y > MAP_HEIGHT - 1) {
      game->ghosts[i].y = 0;
    }
  }
}

int main() {
  struct Game game;
  initGame(&game);

  struct termios oldt, newt;
  tcgetattr(STDIN_FILENO, &oldt);
  newt = oldt;
  newt.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSANOW, &newt);

  while (1) {
    // Get input
    char input = getchar();

    // Move Pacman
    if (input == 'w') {
      movePacman(&game, 0);
    } else if (input == 'd') {
      movePacman(&game, 1);
    } else if (input == 's') {
      movePacman(&game, 2);
    } else if (input == 'a') {
      movePacman(&game, 3);
    }

    // Move ghosts
    moveGhosts(&game);

    // Check for collisions
    for (int i = 0; i < 4; i++) {
      if (game.pacman.x == game.ghosts[i].x && game.pacman.y == game.ghosts[i].y) {
        game.lives--;
        initGame(&game);
      }
    }

    // Draw the map
    drawMap(&game);

    // Sleep for a bit
    usleep(game.pacman.speed);
  }

  tcsetattr(STDIN_FILENO, TCSANOW, &oldt);

  return 0;
}