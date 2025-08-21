//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>
#include <errno.h>

#define FIFO_NAME "myfifo"
#define BUFFER_SIZE 10
#define NUM_RANDOM_NUMBERS 100

int main() {
    int fd_pipe[2]; // file descriptors for pipe
    int producer_running = 1;
    int consumer_running = 1;
    int num_sent = 0;
    int num_received = 0;
    int random_numbers[NUM_RANDOM_NUMBERS];

    if (pipe(fd_pipe) == -1) {
        perror("Error creating pipe");
        exit(EXIT_FAILURE);
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("Error forking process");
        exit(EXIT_FAILURE);
    } else if (pid > 0) {
        close(fd_pipe[0]); // consumer closes read end of pipe

        for (int i = 0; producer_running && num_sent < NUM_RANDOM_NUMBERS; i++) {
            int random_number = rand() % 100;
            write(fd_pipe[1], &random_number, sizeof(int));
            num_sent++;
            printf("Producer sent number: %d\n", random_number);
            fflush(stdout);

            if (num_sent % 10 == 0) {
                sleep(1); // producer sleeps for a second every 10 numbers
            }
        }

        close(fd_pipe[1]); // producer closes write end of pipe
        printf("Producer sent %d random numbers\n", num_sent);
        producer_running = 0;

        wait(NULL); // wait for consumer to finish
        exit(EXIT_SUCCESS);
    } else {
        close(fd_pipe[1]); // producer closes write end of pipe

        for (int i = 0; consumer_running && num_received < NUM_RANDOM_NUMBERS; i++) {
            int received_number;
            ssize_t bytes_received = read(fd_pipe[0], &received_number, sizeof(int));

            if (bytes_received <= 0) {
                perror("Error reading from pipe");
                consumer_running = 0;
                break;
            }

            num_received++;
            random_numbers[num_received - 1] = received_number;
            printf("Consumer received number: %d\n", received_number);
            fflush(stdout);
        }

        close(fd_pipe[0]); // consumer closes read end of pipe
        printf("Consumer received %d random numbers\n", num_received);

        for (int i = 0; i < num_received; i++) {
            printf("Stored number: %d\n", random_numbers[i]);
        }

        exit(EXIT_SUCCESS);
    }
}