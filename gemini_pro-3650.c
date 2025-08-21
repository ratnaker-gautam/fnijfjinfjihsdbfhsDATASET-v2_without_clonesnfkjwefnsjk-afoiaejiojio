//GEMINI-pro DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: light-weight
#define MAP_WIDTH 10
#define MAP_HEIGHT 10
#define INFINITY 99999
typedef struct {
    int x, y;
} Node;
typedef struct {
    Node node;
    int g, h, f;
} Cell;
Cell map[MAP_WIDTH][MAP_HEIGHT];
int closedSet[MAP_WIDTH][MAP_HEIGHT];
int openSet[MAP_WIDTH][MAP_HEIGHT];
int heuristicDistance(Node a, Node b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}
int aStar(Node start, Node end) {
    for (int i = 0; i < MAP_WIDTH; i++) {
        for (int j = 0; j < MAP_HEIGHT; j++) {
            map[i][j].g = INFINITY;
            map[i][j].h = heuristicDistance(map[i][j].node, end);
            map[i][j].f = map[i][j].g + map[i][j].h;
            closedSet[i][j] = 0;
            openSet[i][j] = 0;
        }
    }
    map[start.x][start.y].g = 0;
    map[start.x][start.y].f = map[start.x][start.y].h;
    while (1) {
        Node current;
        int minF = INFINITY;
        for (int i = 0; i < MAP_WIDTH; i++) {
            for (int j = 0; j < MAP_HEIGHT; j++) {
                if (closedSet[i][j] == 0 && openSet[i][j] == 1) {
                    if (map[i][j].f < minF) {
                        minF = map[i][j].f;
                        current = map[i][j].node;
                    }
                }
            }
        }
        if (current.x == end.x && current.y == end.y) {
            return map[current.x][current.y].g;
        }
        closedSet[current.x][current.y] = 1;
        openSet[current.x][current.y] = 0;
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                if (i == 0 && j == 0) {
                    continue;
                }
                Node neighbor = {current.x + i, current.y + j};
                if (neighbor.x >= 0 && neighbor.x < MAP_WIDTH && neighbor.y >= 0 && neighbor.y < MAP_HEIGHT && closedSet[neighbor.x][neighbor.y] == 0) {
                    int tentativeG = map[current.x][current.y].g + 1;
                    if (tentativeG < map[neighbor.x][neighbor.y].g) {
                        map[neighbor.x][neighbor.y].g = tentativeG;
                        map[neighbor.x][neighbor.y].f = map[neighbor.x][neighbor.y].g + map[neighbor.x][neighbor.y].h;
                        openSet[neighbor.x][neighbor.y] = 1;
                    }
                }
            }
        }
    }
}
int main() {
    Node start = {0, 0};
    Node end = {9, 9};
    int cost = aStar(start, end);
    printf("Cost: %d\n", cost);
    return 0;
}