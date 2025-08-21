//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: beginner-friendly
// C program to demonstrate task scheduling using timer interrupts

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

// Task 1: Print "Hello"
void task1() {
    printf("Hello\n");
}

// Task 2: Print "World"
void task2() {
    printf("World\n");
}

// Task 3: Print "!"
void task3() {
    printf("!\n");
}

// Signal handler for timer interrupt
void timer_handler(int signum) {
    static int task_index = 0;

    // Call the appropriate task based on the task index
    switch (task_index) {
        case 0:
            task1();
            break;
        case 1:
            task2();
            break;
        case 2:
            task3();
            break;
    }

    // Increment the task index
    task_index = (task_index + 1) % 3;

    // Reset the timer for the next interrupt
    alarm(1);
}

int main() {
    // Set up the timer interrupt
    signal(SIGALRM, timer_handler);
    alarm(1); // Set the first timer interrupt to occur after 1 second

    // Keep the program running until the user presses Ctrl+C
    while (1) {
        pause();
    }

    return 0;
}