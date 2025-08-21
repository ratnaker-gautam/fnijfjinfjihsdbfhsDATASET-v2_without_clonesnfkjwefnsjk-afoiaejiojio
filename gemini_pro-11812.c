//GEMINI-pro DATASET v1.0 Category: Educational ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_N 1000
#define MAX_M 1000

int main() {
    int n, m;
    scanf("%d %d", &n, &m);

    int adj[MAX_N][MAX_M];
    int vis[MAX_N][MAX_M];
    memset(vis, 0, sizeof(vis));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            scanf("%d", &adj[i][j]);
        }
    }

    int dx[] = {0, 1, 0, -1};
    int dy[] = {1, 0, -1, 0};

    int cnt = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (vis[i][j] == 0) {
                cnt++;

                int q[MAX_N * MAX_M][2];
                int head = 0, tail = 0;

                q[tail][0] = i;
                q[tail][1] = j;
                tail++;
                vis[i][j] = 1;

                while (head < tail) {
                    int x = q[head][0];
                    int y = q[head][1];
                    head++;

                    for (int k = 0; k < 4; k++) {
                        int nx = x + dx[k];
                        int ny = y + dy[k];

                        if (nx >= 0 && nx < n && ny >= 0 && ny < m && vis[nx][ny] == 0 && adj[nx][ny] == adj[x][y]) {
                            vis[nx][ny] = 1;
                            q[tail][0] = nx;
                            q[tail][1] = ny;
                            tail++;
                        }
                    }
                }
            }
        }
    }

    printf("%d\n", cnt);

    return 0;
}