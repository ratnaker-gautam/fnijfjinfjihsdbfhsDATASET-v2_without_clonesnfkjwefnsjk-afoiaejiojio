//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <math.h>

#define MAX_STRING_LENGTH 1024
#define NUM_PROCESSES 4

// Structure to store the data to be communicated
struct data {
    int num;
    double mean;
    double stddev;
};

// Function to generate random data
void generate_data(struct data *data) {
    int i;
    for (i = 0; i < 10; i++) {
        data->num = rand() % 100;
        data->mean = (double)data->num / 100.0;
        data->stddev = sqrt((double)((i % 2) ? 1 : 2) / 100.0);
    }
}

// Function to communicate data between processes
void communicate(pid_t pid) {
    int fd[2];
    char buffer[MAX_STRING_LENGTH];
    struct data data;

    // Create a pipe for communication
    pipe(fd);

    // Fork a new process
    if (pid == 0) {
        // Parent process
        generate_data(&data);
        write(fd[1], &data, sizeof(data));
        exit(0);
    } else {
        // Child process
        read(fd[0], &data, sizeof(data));
        printf("Received data: %d, mean: %f, stddev: %f\n", data.num, data.mean, data.stddev);
    }

    // Close the pipe
    close(fd[0]);
    close(fd[1]);
}

int main() {
    pid_t pid[NUM_PROCESSES];
    struct data data;

    // Initialize the data
    generate_data(&data);

    // Fork the processes
    for (int i = 0; i < NUM_PROCESSES; i++) {
        pid[i] = fork();
        if (pid[i] == 0) {
            communicate(i);
        }
    }

    // Wait for all processes to finish
    for (int i = 0; i < NUM_PROCESSES; i++) {
        wait(NULL);
    }

    return 0;
}