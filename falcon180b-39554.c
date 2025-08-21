//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_FORTUNES 100
#define NUM_THREADS 5

struct fortune {
    char text[80];
    int length;
};

void *print_fortune(void *arg) {
    int i;
    struct fortune *fortune = (struct fortune *) arg;

    for (i = 0; i < fortune->length; i++) {
        printf("%c", fortune->text[i]);
        usleep(25000); // Pause for 25ms between characters
    }
    printf("\n");

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int i, rc;
    struct fortune fortunes[MAX_FORTUNES] = {
        {"You will have good luck today. ", 31},
        {"A new opportunity is coming your way. ", 45},
        {"You will meet someone special soon. ", 38},
        {"Your hard work will pay off. ", 32},
        {"A surprise awaits you. ", 25},
        {"Success is within reach. ", 28},
        {"You will receive a gift. ", 24},
        {"Your dreams will come true. ", 33},
        {"You are loved and appreciated. ", 41},
        {"Your future is bright. ", 27}
    };

    srand(time(NULL));

    for (i = 0; i < NUM_THREADS; i++) {
        int index = rand() % MAX_FORTUNES;
        rc = pthread_create(&threads[i], NULL, print_fortune, &fortunes[index]);
        if (rc) {
            printf("Error: Unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}