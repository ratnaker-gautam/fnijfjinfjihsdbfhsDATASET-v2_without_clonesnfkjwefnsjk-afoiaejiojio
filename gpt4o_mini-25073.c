//GPT-4o-mini DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <ncurses.h>

// Define the maximum number of Fibonacci numbers to display
#define MAX_NUM 30

// Struct to hold Fibonacci numbers and their index
typedef struct {
    int index;
    long long value;
} Fibonacci;

// Array to hold Fibonacci numbers
Fibonacci fibNumbers[MAX_NUM];
pthread_mutex_t mutex;

// Function to calculate Fibonacci numbers
void* calculate_fibonacci(void* arg) {
    int n = *(int*)arg;
    long long a = 0, b = 1, next;

    for (int i = 0; i < n; i++) {
        pthread_mutex_lock(&mutex);
        fibNumbers[i].index = i;
        fibNumbers[i].value = a;

        // Simulate some processing time for display
        usleep(500000); 
        
        // Print to the console, locked to avoid race conditions
        printw("Fibonacci[%d] = %lld\n", i, a);
        refresh();
        pthread_mutex_unlock(&mutex);

        next = a + b;
        a = b;
        b = next;
    }
    return NULL;
}

// Function to visualize Fibonacci numbers in a grid
void visualize_fibonacci() {
    // Initialize ncurses
    initscr();
    noecho();
    curs_set(FALSE);
    keypad(stdscr, TRUE);

    // Set up title
    mvprintw(0, 0, "Fibonacci Sequence Visualizer");
    mvprintw(2, 0, "Press 'q' to exit...");

    int ch;
    while ((ch = getch()) != 'q') {
        // Display numbers in a grid format
        for (int i = 0; i < MAX_NUM; i++) {
            int y = 3 + i;
            int x = 0;
            if (i % 5 == 0 && i != 0) {
                x += 20; // Move to the next column
                y = 3 + (i / 5); // Move to the next row
            }
            mvprintw(y, x, "%-10lld", fibNumbers[i].value);
        }
        refresh();
    }

    // Clean up and exit ncurses
    endwin();
}

int main() {
    pthread_t thread_id;
    int num_fib = MAX_NUM;

    // Initialize the mutex
    if (pthread_mutex_init(&mutex, NULL) != 0) {
        fprintf(stderr, "Mutex initialization failed\n");
        return 1;
    }

    // Create a thread to calculate Fibonacci numbers
    if (pthread_create(&thread_id, NULL, calculate_fibonacci, &num_fib) != 0) {
        fprintf(stderr, "Thread creation failed\n");
        return 1;
    }

    // Visualize the Fibonacci numbers
    visualize_fibonacci();

    // Wait for the calculation thread to finish
    pthread_join(thread_id, NULL);

    // Destroy the mutex
    pthread_mutex_destroy(&mutex);

    return 0;
}