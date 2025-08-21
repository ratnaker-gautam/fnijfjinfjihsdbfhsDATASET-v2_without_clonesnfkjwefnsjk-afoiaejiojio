//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_THREADS 10
#define MAX_FORTUNES 100

typedef struct {
    char fortune[80];
} Fortune;

void generate_fortune(Fortune *fortune) {
    static const char *const fortunes[] = {
        "You will meet someone special today.",
        "A great opportunity is coming your way.",
        "You will receive good news soon.",
        "A friend will surprise you with a gift.",
        "You will overcome a challenge with ease.",
        "You will find success in your endeavors.",
        "Your hard work will pay off.",
        "You will experience a moment of pure joy.",
        "You will discover a hidden talent.",
        "You will have a pleasant surprise encounter."
    };

    srand(time(NULL));
    int index = rand() % sizeof(fortunes) / sizeof(fortunes[0]);

    strcpy(fortune->fortune, fortunes[index]);
}

void *thread_func(void *arg) {
    Fortune *fortune = (Fortune *)arg;

    printf("Your fortune: %s\n", fortune->fortune);

    return NULL;
}

int main() {
    Fortune fortunes[MAX_THREADS];
    pthread_t threads[MAX_THREADS];

    srand(time(NULL));

    for (int i = 0; i < MAX_THREADS; ++i) {
        generate_fortune(&fortunes[i]);

        pthread_create(&threads[i], NULL, thread_func, &fortunes[i]);
    }

    for (int i = 0; i < MAX_THREADS; ++i) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}