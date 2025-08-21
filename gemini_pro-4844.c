//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// GALAXY CONSTANTS
#define GALAXY_WIDTH 100
#define GALAXY_HEIGHT 100
#define NUM_STARS 1000
#define NUM_PLANETS 500
#define NUM_SHIPS 10

// SHIP TYPES
#define SHIP_TYPE_PLAYER 0
#define SHIP_TYPE_ENEMY 1

// SHIP ATTRIBUTES
#define SHIP_ATTR_X 0
#define SHIP_ATTR_Y 1
#define SHIP_ATTR_VX 2
#define SHIP_ATTR_VY 3
#define SHIP_ATTR_TYPE 4
#define SHIP_ATTR_HEALTH 5

// GAME STATE
#define GAME_STATE_RUNNING 0
#define GAME_STATE_OVER 1

// PROTOTYPES
void init_galaxy(int galaxy[GALAXY_WIDTH][GALAXY_HEIGHT]);
void init_ships(int ships[NUM_SHIPS][6]);
void update_ships(int ships[NUM_SHIPS][6]);
void draw_galaxy(int galaxy[GALAXY_WIDTH][GALAXY_HEIGHT], int ships[NUM_SHIPS][6]);
void check_collisions(int ships[NUM_SHIPS][6]);

// MAIN FUNCTION
int main() {
  // SEED THE RANDOM NUMBER GENERATOR
  srand(time(NULL));

  // INITIALIZE THE GALAXY
  int galaxy[GALAXY_WIDTH][GALAXY_HEIGHT];
  init_galaxy(galaxy);

  // INITIALIZE THE SHIPS
  int ships[NUM_SHIPS][6];
  init_ships(ships);

  // GAME LOOP
  int game_state = GAME_STATE_RUNNING;
  while (game_state == GAME_STATE_RUNNING) {
    // UPDATE THE SHIPS
    update_ships(ships);

    // DRAW THE GALAXY
    draw_galaxy(galaxy, ships);

    // CHECK FOR COLLISIONS
    check_collisions(ships);
  }

  // GAME OVER
  printf("GAME OVER!\n");

  return 0;
}

// FUNCTION DEFINITIONS

// INITIALIZE THE GALAXY
void init_galaxy(int galaxy[GALAXY_WIDTH][GALAXY_HEIGHT]) {
  for (int i = 0; i < GALAXY_WIDTH; i++) {
    for (int j = 0; j < GALAXY_HEIGHT; j++) {
      galaxy[i][j] = 0;
    }
  }

  // ADD STARS
  for (int i = 0; i < NUM_STARS; i++) {
    int x = rand() % GALAXY_WIDTH;
    int y = rand() % GALAXY_HEIGHT;
    galaxy[x][y] = 1;
  }

  // ADD PLANETS
  for (int i = 0; i < NUM_PLANETS; i++) {
    int x = rand() % GALAXY_WIDTH;
    int y = rand() % GALAXY_HEIGHT;
    galaxy[x][y] = 2;
  }
}

// INITIALIZE THE SHIPS
void init_ships(int ships[NUM_SHIPS][6]) {
  // PLAYER SHIP
  ships[0][SHIP_ATTR_X] = GALAXY_WIDTH / 2;
  ships[0][SHIP_ATTR_Y] = GALAXY_HEIGHT / 2;
  ships[0][SHIP_ATTR_VX] = 0;
  ships[0][SHIP_ATTR_VY] = 0;
  ships[0][SHIP_ATTR_TYPE] = SHIP_TYPE_PLAYER;
  ships[0][SHIP_ATTR_HEALTH] = 100;

  // ENEMY SHIPS
  for (int i = 1; i < NUM_SHIPS; i++) {
    int x = rand() % GALAXY_WIDTH;
    int y = rand() % GALAXY_HEIGHT;
    ships[i][SHIP_ATTR_X] = x;
    ships[i][SHIP_ATTR_Y] = y;
    ships[i][SHIP_ATTR_VX] = rand() % 5 - 2;
    ships[i][SHIP_ATTR_VY] = rand() % 5 - 2;
    ships[i][SHIP_ATTR_TYPE] = SHIP_TYPE_ENEMY;
    ships[i][SHIP_ATTR_HEALTH] = 50;
  }
}

// UPDATE THE SHIPS
void update_ships(int ships[NUM_SHIPS][6]) {
  for (int i = 0; i < NUM_SHIPS;
       i++) { // UPDATE THE PLAYER SHIP
    if (ships[i][SHIP_ATTR_TYPE] == SHIP_TYPE_PLAYER) {
      // GET THE PLAYER'S INPUT
      char input = getchar();

      // MOVE THE SHIP BASED ON THE INPUT
      switch (input) {
      case 'w':
        ships[i][SHIP_ATTR_Y]--;
        break;
      case 's':
        ships[i][SHIP_ATTR_Y]++;
        break;
      case 'a':
        ships[i][SHIP_ATTR_X]--;
        break;
      case 'd':
        ships[i][SHIP_ATTR_X]++;
        break;
      }
    }

    // UPDATE THE ENEMY SHIPS
    else {
      // MOVE THE SHIP BASED ON ITS VELOCITY
      ships[i][SHIP_ATTR_X] += ships[i][SHIP_ATTR_VX];
      ships[i][SHIP_ATTR_Y] += ships[i][SHIP_ATTR_VY];

      // WRAP THE SHIP AROUND THE EDGES OF THE GALAXY
      if (ships[i][SHIP_ATTR_X] < 0) {
        ships[i][SHIP_ATTR_X] = GALAXY_WIDTH - 1;
      } else if (ships[i][SHIP_ATTR_X] >= GALAXY_WIDTH) {
        ships[i][SHIP_ATTR_X] = 0;
      }
      if (ships[i][SHIP_ATTR_Y] < 0) {
        ships[i][SHIP_ATTR_Y] = GALAXY_HEIGHT - 1;
      } else if (ships[i][SHIP_ATTR_Y] >= GALAXY_HEIGHT) {
        ships[i][SHIP_ATTR_Y] = 0;
      }
    }
  }
}

// DRAW THE GALAXY
void draw_galaxy(int galaxy[GALAXY_WIDTH][GALAXY_HEIGHT], int ships[NUM_SHIPS][6
                                                                 ]) {
  // CLEAR THE SCREEN
  system("clear");

  // DRAW THE GALAXY
  for (int i = 0; i < GALAXY_WIDTH; i++) {
    for (int j = 0; j < GALAXY_HEIGHT; j++) {
      switch (galaxy[i][j]) {
      case 0:
        printf(" ");
        break;
      case 1:
        printf("*");
        break;
      case 2:
        printf("o");
        break;
      }
    }
    printf("\n");
  }

  // DRAW THE SHIPS
  for (int i = 0; i < NUM_SHIPS; i++) {
    printf("Ship %d: (%d, %d)\n", i, ships[i][SHIP_ATTR_X], ships[i][SHIP_ATTR_Y]);
  }
}

// CHECK FOR COLLISIONS
void check_collisions(int ships[NUM_SHIPS][6]) {
  for (int i = 0; i < NUM_SHIPS; i++) {
    for (int j = i + 1; j < NUM_SHIPS; j++) {
      // CHECK FOR A COLLISION BETWEEN SHIP I AND SHIP J
      if (ships[i][SHIP_ATTR_X] == ships[j][SHIP_ATTR_X] &&
          ships[i][SHIP_ATTR_Y] == ships[j][SHIP_ATTR_Y]) {
        // THE SHIPS HAVE COLLIDED!

        // DECREASE THE HEALTH OF BOTH SHIPS
        ships[i][SHIP_ATTR_HEALTH] -= 10;
        ships[j][SHIP_ATTR_HEALTH] -= 10;

        // CHECK IF EITHER SHIP HAS BEEN DESTROYED
        if (ships[i][SHIP_ATTR_HEALTH] <= 0) {
          // SHIP I HAS BEEN DESTROYED
          ships[i][SHIP_ATTR_TYPE] = -1;
        }
        if (ships[j][SHIP_ATTR_HEALTH] <= 0) {
          // SHIP J HAS BEEN DESTROYED
          ships[j][SHIP_ATTR_TYPE] = -1;
        }
      }
    }
  }
}