//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: intelligent
// Procedurally Generated Maze in C
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50
#define N_ROOMS 10
#define N_TUNNELS 50

// Data structure to represent a room
typedef struct {
  int x;
  int y;
  int width;
  int height;
} Room;

// Data structure to represent a tunnel
typedef struct {
  int x1;
  int y1;
  int x2;
  int y2;
} Tunnel;

// Function to generate a random integer between min and max
int randint(int min, int max) {
  return min + (rand() % (max - min + 1));
}

// Function to generate a room
Room generate_room() {
  Room room;
  room.x = randint(0, WIDTH - 1);
  room.y = randint(0, HEIGHT - 1);
  room.width = randint(5, 10);
  room.height = randint(5, 10);
  return room;
}

// Function to generate a tunnel
Tunnel generate_tunnel(Room room1, Room room2) {
  Tunnel tunnel;
  tunnel.x1 = room1.x + room1.width / 2;
  tunnel.y1 = room1.y + room1.height / 2;
  tunnel.x2 = room2.x + room2.width / 2;
  tunnel.y2 = room2.y + room2.height / 2;
  return tunnel;
}

// Function to generate a maze
void generate_maze() {
  // Initialize the maze
  int maze[WIDTH][HEIGHT] = {0};

  // Generate the rooms
  Room rooms[N_ROOMS];
  for (int i = 0; i < N_ROOMS; i++) {
    rooms[i] = generate_room();
  }

  // Generate the tunnels
  Tunnel tunnels[N_TUNNELS];
  for (int i = 0; i < N_TUNNELS; i++) {
    int room1_index = randint(0, N_ROOMS - 1);
    int room2_index = randint(0, N_ROOMS - 1);
    while (room1_index == room2_index) {
      room2_index = randint(0, N_ROOMS - 1);
    }
    tunnels[i] = generate_tunnel(rooms[room1_index], rooms[room2_index]);
  }

  // Fill the maze with tunnels
  for (int i = 0; i < N_TUNNELS; i++) {
    for (int x = tunnels[i].x1; x <= tunnels[i].x2; x++) {
      for (int y = tunnels[i].y1; y <= tunnels[i].y2; y++) {
        maze[x][y] = 1;
      }
    }
  }

  // Print the maze
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (maze[x][y] == 0) {
        printf(" ");
      } else {
        printf("█");
      }
    }
    printf("\n");
  }
}

int main() {
  srand(time(NULL));
  generate_maze();
  return 0;
}