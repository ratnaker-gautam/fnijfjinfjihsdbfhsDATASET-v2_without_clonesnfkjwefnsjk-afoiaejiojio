//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_THREADS 4
#define MAX_TASKS 100

typedef struct task {
    int type;
    int x;
    int y;
    int w;
    int h;
    uint8_t *data;
} task_t;

typedef struct thread_data {
    task_t *tasks;
    int num_tasks;
    sem_t sem;
} thread_data_t;

void *thread_main(void *arg) {
    thread_data_t *data = (thread_data_t *)arg;
    while (true) {
        sem_wait(&data->sem);
        if (data->num_tasks == 0) {
            break;
        }
        task_t *task = &data->tasks[data->num_tasks - 1];
        data->num_tasks--;
        switch (task->type) {
        case 0:
            // Fill rectangle with color
            for (int i = task->x; i < task->x + task->w; i++) {
                for (int j = task->y; j < task->y + task->h; j++) {
                    task->data[i + j * task->w] = 0xFF;
                }
            }
            break;
        case 1:
            // Draw line
            for (int i = task->x; i < task->x + task->w; i++) {
                task->data[i + task->y * task->w] = 0xFF;
            }
            break;
        case 2:
            // Draw circle
            for (int i = -task->w / 2; i <= task->w / 2; i++) {
                for (int j = -task->h / 2; j <= task->h / 2; j++) {
                    if (i * i + j * j <= task->w * task->h / 4) {
                        task->data[(task->x + i) + (task->y + j) * task->w] = 0xFF;
                    }
                }
            }
            break;
        }
        free(task->data);
        free(task);
    }
    return NULL;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <image file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(argv[1], "rb");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    fseek(fp, 0, SEEK_END);
    long file_size = ftell(fp);
    rewind(fp);

    uint8_t *data = malloc(file_size);
    if (data == NULL) {
        perror("malloc");
        fclose(fp);
        return EXIT_FAILURE;
    }

    fread(data, 1, file_size, fp);
    fclose(fp);

    int w = 640;
    int h = 480;

    task_t *tasks = malloc(sizeof(task_t) * MAX_TASKS);
    if (tasks == NULL) {
        perror("malloc");
        free(data);
        return EXIT_FAILURE;
    }

    int num_tasks = 0;

    // Draw a red rectangle
    tasks[num_tasks].type = 0;
    tasks[num_tasks].x = 100;
    tasks[num_tasks].y = 100;
    tasks[num_tasks].w = 100;
    tasks[num_tasks].h = 100;
    tasks[num_tasks].data = malloc(w * h);
    if (tasks[num_tasks].data == NULL) {
        perror("malloc");
        free(tasks);
        free(data);
        return EXIT_FAILURE;
    }
    num_tasks++;

    // Draw a green line
    tasks[num_tasks].type = 1;
    tasks[num_tasks].x = 200;
    tasks[num_tasks].y = 200;
    tasks[num_tasks].w = 100;
    tasks[num_tasks].h = 0;
    tasks[num_tasks].data = malloc(w * h);
    if (tasks[num_tasks].data == NULL) {
        perror("malloc");
        free(tasks);
        free(data);
        return EXIT_FAILURE;
    }
    num_tasks++;

    // Draw a blue circle
    tasks[num_tasks].type = 2;
    tasks[num_tasks].x = 300;
    tasks[num_tasks].y = 300;
    tasks[num_tasks].w = 100;
    tasks[num_tasks].h = 100;
    tasks[num_tasks].data = malloc(w * h);
    if (tasks[num_tasks].data == NULL) {
        perror("malloc");
        free(tasks);
        free(data);
        return EXIT_FAILURE;
    }
    num_tasks++;

    pthread_t threads[MAX_THREADS];
    thread_data_t thread_data[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++) {
        thread_data[i].tasks = tasks;
        thread_data[i].num_tasks = num_tasks;
        sem_init(&thread_data[i].sem, 0, 0);
        pthread_create(&threads[i], NULL, thread_main, &thread_data[i]);
    }

    for (int i = 0; i < num_tasks; i++) {
        sem_post(&thread_data[i % MAX_THREADS].sem);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Write the image to a file
    fp = fopen("output.ppm", "wb");
    if (fp == NULL) {
        perror("fopen");
        free(tasks);
        free(data);
        return EXIT_FAILURE;
    }

    fprintf(fp, "P6\n%d %d\n255\n", w, h);
    fwrite(data, 1, w * h, fp);
    fclose(fp);

    free(tasks);
    free(data);

    return EXIT_SUCCESS;
}