//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 100
#define MAX_ROADS 1000
#define INF 999999

typedef struct {
    int id;
    int x;
    int y;
} City;

typedef struct {
    int start;
    int end;
    int distance;
} Road;

City cities[MAX_CITIES];
Road roads[MAX_ROADS];

void init() {
    int i, j;
    for (i = 0; i < MAX_CITIES; i++) {
        cities[i].id = i;
        cities[i].x = rand() % 100;
        cities[i].y = rand() % 100;
    }

    for (i = 0; i < MAX_ROADS; i++) {
        roads[i].start = rand() % MAX_CITIES;
        roads[i].end = rand() % MAX_CITIES;
        while (roads[i].start == roads[i].end) {
            roads[i].end = rand() % MAX_CITIES;
        }
        roads[i].distance = abs(cities[roads[i].start].x - cities[roads[i].end].x) +
                             abs(cities[roads[i].start].y - cities[roads[i].end].y);
    }
}

void print_solution(int dist[], int n) {
    printf("Total Distance: %d\n", dist[n - 1]);
    printf("Route:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", dist[i]);
    }
    printf("\n");
}

void dijkstra(int start, int end) {
    int n = MAX_CITIES;
    int dist[n];
    int visited[n];

    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        visited[i] = 0;
    }

    dist[start] = 0;

    for (int count = 0; count < n - 1; count++) {
        int u = -1;
        int min = INF;

        for (int i = 0; i < n; i++) {
            if (!visited[i] && dist[i] <= min) {
                min = dist[i];
                u = i;
            }
        }

        visited[u] = 1;

        for (int v = 0; v < n; v++) {
            if (!visited[v] && roads[u].distance + dist[u] < dist[v]) {
                dist[v] = roads[u].distance + dist[u];
            }
        }
    }

    print_solution(dist, n);
}

int main() {
    srand(time(0));
    init();
    int start, end;

    printf("Enter the starting city ID: ");
    scanf("%d", &start);

    printf("Enter the ending city ID: ");
    scanf("%d", &end);

    dijkstra(start, end);

    return 0;
}