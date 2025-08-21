//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/wait.h>

// Statistical functions
double mean(int *data, int n) {
    double sum = 0;
    for (int i = 0; i < n; i++) {
        sum += data[i];
    }
    return sum / n;
}

double variance(int *data, int n) {
    double mu = mean(data, n);
    double sum = 0;
    for (int i = 0; i < n; i++) {
        sum += (data[i] - mu) * (data[i] - mu);
    }
    return sum / (n - 1);
}

double standard_deviation(int *data, int n) {
    return sqrt(variance(data, n));
}

// Shell functions
int main(int argc, char *argv[]) {
    // Parse arguments
    if (argc < 2) {
        fprintf(stderr, "Usage: %s [command] [arguments]\n", argv[0]);
        exit(1);
    }

    // Fork a child process
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(1);
    }

    // Child process
    if (pid == 0) {
        // Redirect stdin and stdout to /dev/null
        int fd = open("/dev/null", O_RDWR);
        dup2(fd, STDIN_FILENO);
        dup2(fd, STDOUT_FILENO);
        close(fd);

        // Execute the command
        execvp(argv[1], argv + 1);

        // If execvp fails, print an error message and exit
        perror("execvp");
        exit(1);
    }

    // Parent process
    else {
        // Wait for the child process to finish
        int status;
        waitpid(pid, &status, 0);

        // Get the exit code of the child process
        int exit_code = WEXITSTATUS(status);

        // Print the statistical data
        printf("Exit code: %d\n", exit_code);
        printf("Mean: %.2f\n", mean(&exit_code, 1));
        printf("Variance: %.2f\n", variance(&exit_code, 1));
        printf("Standard deviation: %.2f\n", standard_deviation(&exit_code, 1));
    }

    return 0;
}