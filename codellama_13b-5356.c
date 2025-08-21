//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: Dennis Ritchie
int main() {
    // Initialize game state
    int state[100][100] = {0};
    int new_state[100][100] = {0};
    int i, j;

    // Print initial state
    for (i = 0; i < 100; i++) {
        for (j = 0; j < 100; j++) {
            printf("%d ", state[i][j]);
        }
        printf("\n");
    }

    // Iterate game
    for (int step = 0; step < 100; step++) {
        // Update new state
        for (i = 0; i < 100; i++) {
            for (j = 0; j < 100; j++) {
                int live_neighbors = 0;
                for (int x = -1; x <= 1; x++) {
                    for (int y = -1; y <= 1; y++) {
                        if (x == 0 && y == 0) continue;
                        if (state[(i+x)%100][(j+y)%100] == 1) {
                            live_neighbors++;
                        }
                    }
                }
                if (live_neighbors == 3) {
                    new_state[i][j] = 1;
                } else if (live_neighbors == 2 && state[i][j] == 1) {
                    new_state[i][j] = 1;
                } else {
                    new_state[i][j] = 0;
                }
            }
        }

        // Print new state
        for (i = 0; i < 100; i++) {
            for (j = 0; j < 100; j++) {
                printf("%d ", new_state[i][j]);
            }
            printf("\n");
        }

        // Update state
        for (i = 0; i < 100; i++) {
            for (j = 0; j < 100; j++) {
                state[i][j] = new_state[i][j];
            }
        }
    }

    return 0;
}