//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_FORTUNES 10
#define BUFFER_SIZE 256

// Function to fetch fortune from the database (array of fortunes)
void fetch_fortune(int fd) {
    char *fortunes[MAX_FORTUNES] = {
        "You will find great wealth soon.",
        "A thrilling time is in your immediate future.",
        "Adventure awaits you with open arms.",
        "Your hard work will soon pay off.",
        "A pleasant surprise is in store for you.",
        "You will meet someone special soon.",
        "Good health will come your way.",
        "Success is just around the corner.",
        "Expect to receive good news soon.",
        "You will discover a new passion."
    };

    // Randomly choose a fortune
    int index = rand() % MAX_FORTUNES;
    write(fd, fortunes[index], strlen(fortunes[index]) + 1);
}

// Function to display fortune
void display_fortune(int fd) {
    char fortune[BUFFER_SIZE];

    // Read fortune from pipeline
    read(fd, fortune, BUFFER_SIZE);
    printf("Your fortune: %s\n", fortune);
}

int main() {
    int fd[2];
    pid_t pid;

    // Create a pipe
    if (pipe(fd) == -1) {
        perror("Pipe creation failed");
        exit(EXIT_FAILURE);
    }

    // Fork a new process for fetching the fortune
    pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) { // Child process
        close(fd[0]); // Close reading end
        srand(getpid()); // Seed random number generator
        fetch_fortune(fd[1]);
        close(fd[1]); // Close writing end
        exit(EXIT_SUCCESS);
    } else { // Parent process
        close(fd[1]); // Close writing end
        // Wait for child process to finish
        wait(NULL);
        display_fortune(fd[0]);
        close(fd[0]); // Close reading end
    }

    return 0;
}