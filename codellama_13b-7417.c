//Code Llama-13B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: calm
int main() {
    int i;
    int j;
    int k;
    int n = 10;
    int m = 5;
    int b = 2;
    int x = 1;
    int y = 2;
    int z = 3;
    int a[n][m];
    int baggage[n][m];
    int passengers[n][m];

    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            a[i][j] = i + j;
            baggage[i][j] = 0;
            passengers[i][j] = 0;
        }
    }

    while (x < 10) {
        for (i = 0; i < n; i++) {
            for (j = 0; j < m; j++) {
                if (a[i][j] == x) {
                    baggage[i][j] = 1;
                    passengers[i][j] = 1;
                }
            }
        }
        x++;
    }

    while (y < 10) {
        for (i = 0; i < n; i++) {
            for (j = 0; j < m; j++) {
                if (a[i][j] == y) {
                    baggage[i][j] = 2;
                    passengers[i][j] = 2;
                }
            }
        }
        y++;
    }

    while (z < 10) {
        for (i = 0; i < n; i++) {
            for (j = 0; j < m; j++) {
                if (a[i][j] == z) {
                    baggage[i][j] = 3;
                    passengers[i][j] = 3;
                }
            }
        }
        z++;
    }

    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            printf("Passenger %d: %d\n", i + 1, passengers[i][j]);
            printf("Baggage %d: %d\n", i + 1, baggage[i][j]);
        }
    }

    return 0;
}