//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

// Structure to store the fortune
typedef struct {
    char *fortune;
    int length;
} Fortune;

// Function to generate a random fortune
Fortune generate_fortune() {
    // Seed the random number generator
    srand(time(NULL));

    // Create an array of possible fortunes
    char *fortunes[] = {
        "You will have a great day today.",
        "You will meet someone special today.",
        "You will win a lot of money today.",
        "You will have a lot of fun today.",
        "You will learn something new today.",
        "You will make a new friend today.",
        "You will have a delicious meal today.",
        "You will get a good night's sleep tonight.",
        "You will have a wonderful dream tonight.",
        "You will wake up feeling refreshed and energized tomorrow."
    };

    // Get a random index into the array
    int index = rand() % 10;

    // Return the fortune at the random index
    Fortune fortune;
    fortune.fortune = fortunes[index];
    fortune.length = strlen(fortunes[index]);
    return fortune;
}

// Function to print a fortune
void print_fortune(Fortune fortune) {
    // Print the fortune
    printf("%s\n", fortune.fortune);
}

// Function to be executed by each thread
void *thread_function(void *arg) {
    // Generate a random fortune
    Fortune fortune = generate_fortune();

    // Print the fortune
    print_fortune(fortune);

    // Return NULL to indicate that the thread has finished executing
    return NULL;
}

int main() {
    // Create a thread pool
    pthread_t threads[10];

    // Create the threads
    for (int i = 0; i < 10; i++) {
        pthread_create(&threads[i], NULL, thread_function, NULL);
    }

    // Join the threads
    for (int i = 0; i < 10; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}