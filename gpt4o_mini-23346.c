//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define ROW 10
#define COL 10

typedef struct {
    int parent_i, parent_j;
    double f, g, h;
} Node;

typedef struct {
    int x, y;
} Point;

Node nodes[ROW][COL];
bool openList[ROW][COL];
bool closedList[ROW][COL];

int startX, startY, goalX, goalY;

double calculateH(int row, int col) {
    return (double)(abs(goalX - row) + abs(goalY - col));
}

bool isValid(int row, int col) {
    return (row >= 0) && (row < ROW) && (col >= 0) && (col < COL) && (nodes[row][col].f == 0);
}

bool isDestination(int row, int col) {
    return (row == goalX && col == goalY);
}

void tracePath() {
    int row = goalX;
    int col = goalY;

    printf("Path: \n");
    while (!(nodes[row][col].parent_i == row && nodes[row][col].parent_j == col)) {
        printf("-> (%d, %d) ", row, col);
        int temp_row = nodes[row][col].parent_i;
        col = nodes[row][col].parent_j;
        row = temp_row;
    }
    printf("-> (%d, %d) \n", row, col); // Start point
}

void aStar() {
    int i, j;
    openList[startX][startY] = true;
    nodes[startX][startY].g = 0.0;
    nodes[startX][startY].h = 0.0;
    nodes[startX][startY].f = nodes[startX][startY].g + nodes[startX][startY].h;

    while (true) {
        double minF = INFINITY;
        int minIndexI = -1, minIndexJ = -1;

        for (i = 0; i < ROW; i++) {
            for (j = 0; j < COL; j++) {
                if (openList[i][j] && nodes[i][j].f < minF) {
                    minF = nodes[i][j].f;
                    minIndexI = i;
                    minIndexJ = j;
                }
            }
        }

        if (minIndexI == -1 && minIndexJ == -1) {
            printf("No Path Found\n");
            return;
        }

        int current_i = minIndexI;
        int current_j = minIndexJ;

        if (isDestination(current_i, current_j)) {
            printf("Path found!\n");
            tracePath();
            return;
        }

        openList[current_i][current_j] = false;
        closedList[current_i][current_j] = true;

        for (i = -1; i <= 1; i++) {
            for (j = -1; j <= 1; j++) {
                if (abs(i) == abs(j)) continue; // Skip diagonals

                int neighbor_i = current_i + i;
                int neighbor_j = current_j + j;

                if (isValid(neighbor_i, neighbor_j) && !closedList[neighbor_i][neighbor_j]) {
                    double gNew = nodes[current_i][current_j].g + 1.0;
                    double hNew = calculateH(neighbor_i, neighbor_j);
                    double fNew = gNew + hNew;

                    if (nodes[neighbor_i][neighbor_j].f == 0 || fNew < nodes[neighbor_i][neighbor_j].f) {
                        nodes[neighbor_i][neighbor_j].g = gNew;
                        nodes[neighbor_i][neighbor_j].h = hNew;
                        nodes[neighbor_i][neighbor_j].f = fNew;
                        nodes[neighbor_i][neighbor_j].parent_i = current_i;
                        nodes[neighbor_i][neighbor_j].parent_j = current_j;

                        openList[neighbor_i][neighbor_j] = true;
                    }
                }
            }
        }
    }
}

int main() {
    // Example: Initialize obstacles
    for (int i = 0; i < ROW; i++)
        for (int j = 0; j < COL; j++) {
            nodes[i][j].f = 0;
            nodes[i][j].g = 0;
            nodes[i][j].h = 0;
            nodes[i][j].parent_i = -1;
            nodes[i][j].parent_j = -1;
            openList[i][j] = false;
            closedList[i][j] = false;
        }

    // Defining start and goal
    startX = 0; startY = 0; // Starting point
    goalX = 7; goalY = 7; // Goal point

    // Define obstacles (0 = free, 1 = occupied)
    nodes[5][5].f = 1; 
    nodes[5][6].f = 1;
    nodes[5][7].f = 1;
    nodes[6][5].f = 1;
    nodes[7][5].f = 1;

    aStar();

    return 0;
}