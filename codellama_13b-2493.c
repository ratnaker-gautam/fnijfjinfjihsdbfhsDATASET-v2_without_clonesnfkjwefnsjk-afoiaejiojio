//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: shocked
void main() {
    printf("Welcome to the Game of Life!\n");
    printf("Enter the number of rows and columns for the grid: ");
    int rows, cols;
    scanf("%d %d", &rows, &cols);

    // Initialize the grid with random values
    int grid[rows][cols];
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            grid[i][j] = rand() % 2;
        }
    }

    // Print the initial grid
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    // Simulate the Game of Life
    int next_grid[rows][cols];
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int alive_neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (i + k < 0 || i + k >= rows || j + l < 0 || j + l >= cols) {
                        continue;
                    }
                    alive_neighbors += grid[i + k][j + l];
                }
            }
            if (grid[i][j] == 0 && alive_neighbors == 3) {
                next_grid[i][j] = 1;
            } else if (grid[i][j] == 1 && (alive_neighbors < 2 || alive_neighbors > 3)) {
                next_grid[i][j] = 0;
            } else {
                next_grid[i][j] = grid[i][j];
            }
        }
    }

    // Print the final grid
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", next_grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}