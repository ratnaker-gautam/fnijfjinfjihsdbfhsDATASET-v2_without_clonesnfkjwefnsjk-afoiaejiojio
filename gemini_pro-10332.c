//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: asynchronous
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

typedef struct {
    char *fortune;
    int length;
} fortune_t;

void *generate_fortune(void *arg) {
    fortune_t *fortune = (fortune_t *)arg;

    // Get a random fortune from the list of fortunes
    srand(time(NULL));
    int random_index = rand() % 10;
    const char *fortunes[] = {
        "You will have a great day!",
        "You will meet someone special.",
        "You will get a promotion.",
        "You will win the lottery.",
        "You will find true love.",
        "You will have a long and happy life.",
        "You will make a lot of money.",
        "You will be successful in everything you do.",
        "You will be loved by everyone.",
        "You will be happy forever."
    };
    fortune->fortune = fortunes[random_index];

    // Calculate the length of the fortune
    fortune->length = strlen(fortune->fortune);

    // Return the fortune
    return fortune;
}

int main() {
    // Create a thread to generate a fortune
    pthread_t thread;
    fortune_t fortune;
    pthread_create(&thread, NULL, generate_fortune, &fortune);

    // Wait for the thread to finish generating the fortune
    pthread_join(thread, NULL);

    // Print the fortune
    printf("%s\n", fortune.fortune);

    return 0;
}