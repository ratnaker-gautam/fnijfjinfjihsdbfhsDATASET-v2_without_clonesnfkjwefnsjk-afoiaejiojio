//Falcon-180B DATASET v1.0 Category: Breakout Game Clone ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

// Define structure for passing data between threads
struct vars {
    int id;
    int score;
};

// Function for updating the score
void *update_score(void *arg) {
    struct vars *data = (struct vars *) arg;
    int id = data->id;
    int score = data->score;

    while(1) {
        score++;
        printf("Thread %d updated score to %d\n", id, score);
        sleep(1);
    }

    return NULL;
}

// Function for creating threads
void create_threads(int num_threads) {
    pthread_t threads[num_threads];
    struct vars data[num_threads];

    int i;
    for(i=0; i<num_threads; i++) {
        data[i].id = i+1;
        data[i].score = 0;

        pthread_create(&threads[i], NULL, update_score, (void *)&data[i]);
    }

    for(i=0; i<num_threads; i++) {
        pthread_join(threads[i], NULL);
    }
}

int main() {
    srand(time(NULL));

    int num_threads = rand() % 10 + 1;

    printf("Creating %d threads...\n", num_threads);
    create_threads(num_threads);

    return 0;
}