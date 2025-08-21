//Code Llama-13B DATASET v1.0 Category: Space Invaders Game Clone ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define SPACESHIP_SYMBOL '*'
#define SPACE_INVADER_SYMBOL 'I'
#define BULLET_SYMBOL '+'
#define EXPLOSION_SYMBOL '#'

typedef struct {
  int x;
  int y;
  int direction;
  int score;
} Spaceship;

typedef struct {
  int x;
  int y;
  int direction;
} SpaceInvader;

void draw_spaceship(Spaceship* spaceship) {
  printf("%c", SPACESHIP_SYMBOL);
}

void draw_space_invader(SpaceInvader* space_invader) {
  printf("%c", SPACE_INVADER_SYMBOL);
}

void draw_bullet(int x, int y) {
  printf("%c", BULLET_SYMBOL);
}

void draw_explosion(int x, int y) {
  printf("%c", EXPLOSION_SYMBOL);
}

void clear_screen() {
  printf("\033[H\033[J");
}

void move_spaceship(Spaceship* spaceship, int direction) {
  spaceship->x += direction;
}

void move_space_invader(SpaceInvader* space_invader, int direction) {
  space_invader->x += direction;
}

void move_bullet(int* x, int* y) {
  *x += 1;
}

void move_explosion(int* x, int* y) {
  *x += 1;
}

void check_collision(Spaceship* spaceship, SpaceInvader* space_invader) {
  if (spaceship->x == space_invader->x && spaceship->y == space_invader->y) {
    printf("Game over!\n");
    exit(0);
  }
}

void check_explosion(int x, int y) {
  if (x == SPACE_INVADER_SYMBOL && y == BULLET_SYMBOL) {
    draw_explosion(x, y);
  }
}

void main() {
  Spaceship spaceship = {WIDTH / 2, HEIGHT - 2, 0, 0};
  SpaceInvader space_invader = {WIDTH / 2, 2, 0, 0};
  int bullet_x = WIDTH / 2;
  int bullet_y = HEIGHT - 1;
  int explosion_x = WIDTH / 2;
  int explosion_y = HEIGHT / 2;
  int direction = 0;

  while (1) {
    clear_screen();
    move_spaceship(&spaceship, direction);
    move_space_invader(&space_invader, direction);
    move_bullet(&bullet_x, &bullet_y);
    move_explosion(&explosion_x, &explosion_y);
    check_collision(&spaceship, &space_invader);
    check_explosion(explosion_x, explosion_y);
    draw_spaceship(&spaceship);
    draw_space_invader(&space_invader);
    draw_bullet(bullet_x, bullet_y);
    draw_explosion(explosion_x, explosion_y);
    printf("\n");
    sleep(1);
  }
}