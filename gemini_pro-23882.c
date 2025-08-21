//GEMINI-pro DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: visionary
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

typedef struct Node
{
    int x, y;
    struct Node *parent;
    float g, h, f;
} Node;

typedef struct Queue
{
    int size;
    int front, rear;
    Node **nodes;
} Queue;

Queue *createQueue(int size)
{
    Queue *queue = (Queue *)malloc(sizeof(Queue));
    queue->size = size;
    queue->front = queue->rear = -1;
    queue->nodes = (Node **)malloc(queue->size * sizeof(Node *));
    return queue;
}

void enqueue(Queue *queue, Node *node)
{
    if (queue->rear == queue->size - 1)
    {
        printf("Queue is full!\n");
        return;
    }
    queue->nodes[++queue->rear] = node;
    if (queue->front == -1)
        queue->front = queue->rear;
}

Node *dequeue(Queue *queue)
{
    if (queue->front == -1)
    {
        printf("Queue is empty!\n");
        return NULL;
    }
    Node *node = queue->nodes[queue->front++];
    if (queue->front > queue->rear)
        queue->front = queue->rear = -1;
    return node;
}

int isEmpty(Queue *queue)
{
    return queue->front == -1;
}

float heuristic(Node *node, Node *goal)
{
    return sqrt(pow(node->x - goal->x, 2) + pow(node->y - goal->y, 2));
}

Node *findLowestF(Queue *openSet)
{
    if (isEmpty(openSet))
        return NULL;
    Node *node = openSet->nodes[openSet->front];
    for (int i = openSet->front + 1; i <= openSet->rear; i++)
        if (openSet->nodes[i]->f < node->f)
            node = openSet->nodes[i];
    return node;
}

void reconstructPath(Node *node)
{
    if (node->parent == NULL)
        return;
    reconstructPath(node->parent);
    printf("(%d, %d) -> ", node->x, node->y);
}

int main()
{
    int width, height;
    printf("Enter the width and height of the grid: ");
    scanf("%d %d", &width, &height);

    int **grid = (int **)malloc(height * sizeof(int *));
    for (int i = 0; i < height; i++)
        grid[i] = (int *)malloc(width * sizeof(int));

    printf("Enter the grid values (0 for obstacles, 1 for open spaces):\n");
    for (int i = 0; i < height; i++)
        for (int j = 0; j < width; j++)
            scanf("%d", &grid[i][j]);

    printf("Enter the starting point (x, y): ");
    int sx, sy;
    scanf("%d %d", &sx, &sy);

    printf("Enter the goal point (x, y): ");
    int gx, gy;
    scanf("%d %d", &gx, &gy);

    Node *start = (Node *)malloc(sizeof(Node));
    start->x = sx;
    start->y = sy;
    start->g = 0;
    start->h = heuristic(start, (Node *){gx, gy, NULL, 0, 0, 0});
    start->f = start->g + start->h;
    start->parent = NULL;

    Node *goal = (Node *){gx, gy, NULL, 0, 0, 0};

    Queue *openSet = createQueue(width * height);
    enqueue(openSet, start);

    while (!isEmpty(openSet))
    {
        Node *node = findLowestF(openSet);
        dequeue(openSet);

        if (node->x == goal->x && node->y == goal->y)
        {
            printf("Path found!\n");
            reconstructPath(node);
            printf("(%d, %d)\n", goal->x, goal->y);
            return 0;
        }

        for (int i = -1; i <= 1; i++)
        {
            for (int j = -1; j <= 1; j++)
            {
                if (i == 0 && j == 0)
                    continue;
                int x = node->x + i;
                int y = node->y + j;
                if (x >= 0 && x < width && y >= 0 && y < height && grid[y][x] != 0)    // if the neighbor is valid, not an obstacle
                {
                    Node *neighbor = (Node *)malloc(sizeof(Node));
                    neighbor->x = x;
                    neighbor->y = y;
                    neighbor->g = node->g + 1;  // cost of moving from the current node to the neighbor
                    neighbor->h = heuristic(neighbor, goal);
                    neighbor->f = neighbor->g + neighbor->h;
                    neighbor->parent = node;

                    int found = 0;
                    for (int k = openSet->front; k <= openSet->rear; k++)
                        if (openSet->nodes[k]->x == neighbor->x && openSet->nodes[k]->y == neighbor->y)
                        {
                            found = 1;
                            if (neighbor->g < openSet->nodes[k]->g)
                            {
                                openSet->nodes[k] = neighbor;
                                break;
                            }
                        }
                    if (!found)
                        enqueue(openSet, neighbor);
                }
            }
        }
    }

    printf("No path found!\n");
    return 1;
}