//Falcon-180B DATASET v1.0 Category: QR code generator ; Style: multi-threaded
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<pthread.h>
#include<math.h>

#define MAX 100
#define WHITE 0
#define BLACK 1

int image[MAX][MAX];
int thread_image[MAX][MAX];
int count = 0;
int x = 0, y = 0;
int total_threads = 0;

void *thread_func(void *arg) {
    int id = *(int*) arg;
    int start_x, start_y;
    int end_x, end_y;
    int i, j;

    start_x = id * (MAX / total_threads) + x;
    start_y = id * (MAX / total_threads) + y;
    end_x = (id + 1) * (MAX / total_threads) - 1;
    end_y = (id + 1) * (MAX / total_threads) - 1;

    for (i = start_x; i <= end_x; i++) {
        for (j = start_y; j <= end_y; j++) {
            if (image[i][j] == WHITE) {
                thread_image[i][j] = BLACK;
            } else {
                thread_image[i][j] = WHITE;
            }
        }
    }

    pthread_exit(0);
}

int main() {
    FILE *fp;
    char ch;
    int i, j;

    fp = fopen("image.txt", "r");

    if (fp == NULL) {
        printf("Error: File not found.\n");
        exit(0);
    }

    for (i = 0; i < MAX; i++) {
        for (j = 0; j < MAX; j++) {
            image[i][j] = WHITE;
            thread_image[i][j] = WHITE;
        }
    }

    total_threads = 8;

    pthread_t threads[total_threads];

    printf("Enter the position of the QR code (x y): ");
    scanf("%d %d", &x, &y);

    while ((ch = fgetc(fp))!= EOF) {
        if (ch == '0') {
            image[x][y] = BLACK;
        }

        x++;
        if (x == MAX) {
            x = 0;
            y++;
        }
    }

    fclose(fp);

    for (i = 0; i < total_threads; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void*)i);
    }

    for (i = 0; i < total_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    fp = fopen("qrcode.txt", "w");

    for (i = 0; i < MAX; i++) {
        for (j = 0; j < MAX; j++) {
            if (thread_image[i][j] == BLACK) {
                fprintf(fp, "1");
            } else {
                fprintf(fp, "0");
            }
        }
        fprintf(fp, "\n");
    }

    fclose(fp);

    return 0;
}