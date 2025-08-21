//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5

struct thread_data {
    int thread_id;
    char *music_file;
};

void *play_music(void *arg) {
    struct thread_data *data = arg;
    FILE *fp;
    char ch;
    printf("Playing music file %s in thread %d\n", data->music_file, data->thread_id);
    fp = fopen(data->music_file, "r");
    if (fp == NULL) {
        printf("Error: Unable to open file\n");
        exit(1);
    }
    while ((ch = fgetc(fp))!= EOF) {
        printf("%c", ch);
    }
    fclose(fp);
    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct thread_data data[NUM_THREADS];
    int i, rc;

    for (i = 0; i < NUM_THREADS; i++) {
        data[i].thread_id = i + 1;
        data[i].music_file = "music_file.txt"; // You can replace this with any music file path
        rc = pthread_create(&threads[i], NULL, play_music, &data[i]);
        if (rc) {
            printf("Error: Unable to create thread, %d\n", rc);
            exit(1);
        }
    }

    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);
        if (rc) {
            printf("Error: Unable to join thread, %d\n", rc);
            exit(1);
        }
    }

    return 0;
}