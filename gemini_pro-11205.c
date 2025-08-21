//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: Sherlock Holmes
// A foggy night in Victorian London...

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

// Define our trusty map of Baker Street
#define BAKER_STREET_LENGTH 10
#define BAKER_STREET_WIDTH 15

// The case of the stolen snuff box
char bakerStreet[BAKER_STREET_LENGTH][BAKER_STREET_WIDTH] = {
  {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
  {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
  {'#', ' ', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', ' ', ' ', '#'},
  {'#', ' ', '#', ' ', '#', ' ', ' ', ' ', ' ', ' ', ' ', '#', ' ', ' ', '#'},
  {'#', ' ', '#', ' ', '#', ' ', '#', '#', '#', '#', ' ', '#', ' ', ' ', '#'},
  {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
  {'#', ' ', '#', '#', '#', ' ', '#', ' ', ' ', '#', ' ', '#', ' ', ' ', '#'},
  {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
  {'#', ' ', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', ' ', ' ', '#'},
  {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
};

// Mark the start and end points of Holmes' investigation
#define START_X 1
#define START_Y 1
#define END_X 13
#define END_Y 10

// A queue to hold the path Holmes will take
typedef struct queueNode {
  int x;
  int y;
  struct queueNode *next;
} QueueNode;

QueueNode *front = NULL;
QueueNode *rear = NULL;

// Function to add a node to the queue
void enqueue(int x, int y) {
  QueueNode *newNode = (QueueNode*)malloc(sizeof(QueueNode));
  newNode->x = x;
  newNode->y = y;
  newNode->next = NULL;

  if (front == NULL && rear == NULL) {
    front = newNode;
    rear = newNode;
  } else {
    rear->next = newNode;
    rear = newNode;
  }
}

// Function to remove a node from the queue
QueueNode* dequeue() {
  if (front == NULL) {
    return NULL;
  }

  QueueNode *temp = front;
  front = front->next;
  if (front == NULL) {
    rear = NULL;
  }

  return temp;
}

// Function to check if a cell is valid
bool isValid(int x, int y) {
  if (x < 0 || x >= BAKER_STREET_LENGTH) {
    return false;
  }
  if (y < 0 || y >= BAKER_STREET_WIDTH) {
    return false;
  }
  if (bakerStreet[x][y] == '#') {
    return false;
  }
  return true;
}

// Function to find the shortest path using BFS
int findShortestPath() {
  // Initialize distances to infinity
  int distances[BAKER_STREET_LENGTH][BAKER_STREET_WIDTH];
  for (int i = 0; i < BAKER_STREET_LENGTH; i++) {
    for (int j = 0; j < BAKER_STREET_WIDTH; j++) {
      distances[i][j] = -1;
    }
  }

  // Mark the start point with distance 0
  distances[START_X][START_Y] = 0;

  // Create a queue to store the cells to be visited
  enqueue(START_X, START_Y);

  // While the queue is not empty
  while (front != NULL) {
    // Dequeue the current cell
    QueueNode *current = dequeue();

    // If the current cell is the end point, return the distance
    if (current->x == END_X && current->y == END_Y) {
      return distances[current->x][current->y];
    }

    // Check the neighbors of the current cell
    int x = current->x;
    int y = current->y;
    if (isValid(x + 1, y) && distances[x + 1][y] == -1) {
      distances[x + 1][y] = distances[x][y] + 1;
      enqueue(x + 1, y);
    }
    if (isValid(x - 1, y) && distances[x - 1][y] == -1) {
      distances[x - 1][y] = distances[x][y] + 1;
      enqueue(x - 1, y);
    }
    if (isValid(x, y + 1) && distances[x][y + 1] == -1) {
      distances[x][y + 1] = distances[x][y] + 1;
      enqueue(x, y + 1);
    }
    if (isValid(x, y - 1) && distances[x][y - 1] == -1) {
      distances[x][y - 1] = distances[x][y] + 1;
      enqueue(x, y - 1);
    }
  }

  // No path found
  return -1;
}

int main() {
  // Holmes begins his investigation
  int pathLength = findShortestPath();

  // Print the results
  if (pathLength == -1) {
    printf("My dear Watson, it appears the snuff box is irretrievable.\n");
  } else {
    printf("Elementary, my dear Watson! The shortest path to the snuff box is %d steps.\n", pathLength);
  }

  return 0;
}