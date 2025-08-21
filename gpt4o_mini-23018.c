//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define GRID_SIZE 20
#define OPEN_SITE 1
#define BLOCKED_SITE 0

typedef struct {
    int id;
    int size;
} Component;

int grid[GRID_SIZE][GRID_SIZE];
Component components[GRID_SIZE * GRID_SIZE];
int component_count = 0;

void initialize_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = BLOCKED_SITE;
        }
    }
}

void print_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j] == OPEN_SITE) {
                printf(". ");
            } else {
                printf("# ");
            }
        }
        printf("\n");
    }
}

bool is_in_bounds(int x, int y) {
    return (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE);
}

void union_components(int comp1, int comp2) {
    if (components[comp1].size < components[comp2].size) {
        components[comp2].size += components[comp1].size;
        components[comp1].id = comp2;
    } else {
        components[comp1].size += components[comp2].size;
        components[comp2].id = comp1;
    }
}

void dfs(int x, int y, int comp_id) {
    if (!is_in_bounds(x, y) || grid[x][y] == BLOCKED_SITE) return;

    grid[x][y] = OPEN_SITE;
    components[comp_id].size++;

    // Explore neighbors: Up, Down, Left, Right
    dfs(x - 1, y, comp_id);
    dfs(x + 1, y, comp_id);
    dfs(x, y - 1, comp_id);
    dfs(x, y + 1, comp_id);
}

void generate_open_sites(float probability) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if ((float)rand() / RAND_MAX < probability) {
                grid[i][j] = OPEN_SITE;
            }
        }
    }
}

void find_components() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j] == OPEN_SITE) {
                components[component_count].id = component_count;
                components[component_count].size = 0;

                dfs(i, j, component_count);
                component_count++;
            }
        }
    }
}

void print_component_sizes() {
    printf("Component Sizes:\n");
    for (int i = 0; i < component_count; i++) {
        printf("Component %d: Size: %d\n", components[i].id, components[i].size);
    }
}

int main() {
    srand(time(NULL));
    initialize_grid();
    
    float open_probability = 0.4;
    generate_open_sites(open_probability);
    
    printf("Percolation grid:\n");
    print_grid();
    
    find_components();
    print_component_sizes();

    return 0;
}