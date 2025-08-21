//Code Llama-13B DATASET v1.0 Category: Database Indexing System ; Style: systematic
void main() {
    // Declare variables
    int n, i, j, temp;
    int a[100];
    int b[100];
    int c[100];
    int d[100];
    int e[100];

    // Get input
    scanf("%d", &n);

    // Read array a
    for (i = 0; i < n; i++) {
        scanf("%d", &a[i]);
    }

    // Read array b
    for (i = 0; i < n; i++) {
        scanf("%d", &b[i]);
    }

    // Read array c
    for (i = 0; i < n; i++) {
        scanf("%d", &c[i]);
    }

    // Read array d
    for (i = 0; i < n; i++) {
        scanf("%d", &d[i]);
    }

    // Read array e
    for (i = 0; i < n; i++) {
        scanf("%d", &e[i]);
    }

    // Sort arrays a, b, c, d, and e
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (a[i] > a[j]) {
                temp = a[i];
                a[i] = a[j];
                a[j] = temp;
            }
        }
    }

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (b[i] > b[j]) {
                temp = b[i];
                b[i] = b[j];
                b[j] = temp;
            }
        }
    }

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (c[i] > c[j]) {
                temp = c[i];
                c[i] = c[j];
                c[j] = temp;
            }
        }
    }

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (d[i] > d[j]) {
                temp = d[i];
                d[i] = d[j];
                d[j] = temp;
            }
        }
    }

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (e[i] > e[j]) {
                temp = e[i];
                e[i] = e[j];
                e[j] = temp;
            }
        }
    }

    // Print sorted arrays
    for (i = 0; i < n; i++) {
        printf("%d ", a[i]);
    }
    printf("\n");
    for (i = 0; i < n; i++) {
        printf("%d ", b[i]);
    }
    printf("\n");
    for (i = 0; i < n; i++) {
        printf("%d ", c[i]);
    }
    printf("\n");
    for (i = 0; i < n; i++) {
        printf("%d ", d[i]);
    }
    printf("\n");
    for (i = 0; i < n; i++) {
        printf("%d ", e[i]);
    }
    printf("\n");

    return 0;
}