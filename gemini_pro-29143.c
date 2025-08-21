//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: invasive
#define MAP_SIZE 10
#define MAX_SEARCH_DEPTH 100

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point position;
    int distance;
} Node;

int map[MAP_SIZE][MAP_SIZE];
Node queue[MAX_SEARCH_DEPTH];
int head, tail;

void init_map() {
    for (int i = 0; i < MAP_SIZE; i++) {
        for (int j = 0; j < MAP_SIZE; j++) {
            map[i][j] = (i + j) % 2;
        }
    }
}

int can_move(Point position) {
    return position.x >= 0 && position.x < MAP_SIZE &&
           position.y >= 0 && position.y < MAP_SIZE &&
           map[position.x][position.y] == 0;
}

void enqueue(Node node) {
    queue[tail++] = node;
}

Node dequeue() {
    return queue[head++];
}

Node find_path(Point start, Point end) {
    init_map();
    head = 0;
    tail = 0;
    Node current = {start, 0};
    enqueue(current);
    while (head != tail) {
        current = dequeue();
        if (current.position.x == end.x && current.position.y == end.y) {
            return current;
        }
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                if (i == 0 && j == 0) {
                    continue;
                }
                Point next = {current.position.x + i, current.position.y + j};
                if (can_move(next)) {
                    Node next_node = {next, current.distance + 1};
                    enqueue(next_node);
                }
            }
        }
    }
    return (Node){{-1, -1}, -1};
}

int main() {
    Point start = {0, 0};
    Point end = {MAP_SIZE - 1, MAP_SIZE - 1};
    Node path = find_path(start, end);
    if (path.distance == -1) {
        printf("No path found.\n");
    } else {
        printf("Path found with distance %d.\n", path.distance);
    }
    return 0;
}