//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: decentralized
// Decentralised Benchmarking in C

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Initialise the benchmark
void init_benchmark(double *start_time, double *end_time, int *iterations) {
    *start_time = 0.0;
    *end_time = 0.0;
    *iterations = 0;
}

// Start the benchmark
void start_benchmark(double *start_time) {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    *start_time = tv.tv_sec + tv.tv_usec / 1000000.0;
}

// Stop the benchmark
void stop_benchmark(double *end_time) {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    *end_time = tv.tv_sec + tv.tv_usec / 1000000.0;
}

// Increment the number of iterations
void increment_iterations(int *iterations) {
    (*iterations)++;
}

// Get the elapsed time
double get_elapsed_time(double start_time, double end_time) {
    return end_time - start_time;
}

// Get the average time
double get_average_time(double elapsed_time, int iterations) {
    return elapsed_time / iterations;
}

// Send the benchmark data
void send_benchmark_data(int sockfd, double elapsed_time, int iterations) {
    char buffer[1024];
    sprintf(buffer, "Elapsed time: %f\nIterations: %d\n", elapsed_time, iterations);
    send(sockfd, buffer, strlen(buffer), 0);
}

// Receive the benchmark data
void receive_benchmark_data(int sockfd) {
    char buffer[1024];
    int n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n > 0) {
        printf("%s", buffer);
    }
}

// Main function
int main(int argc, char **argv) {
    // Initialise the benchmark
    double start_time;
    double end_time;
    int iterations;
    init_benchmark(&start_time, &end_time, &iterations);

    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    // Connect to the server
    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(9999);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect");
        exit(1);
    }

    // Start the benchmark
    start_benchmark(&start_time);

    // Perform the benchmark
    for (int i = 0; i < 1000000; i++) {
        increment_iterations(&iterations);
    }

    // Stop the benchmark
    stop_benchmark(&end_time);

    // Get the elapsed time
    double elapsed_time = get_elapsed_time(start_time, end_time);

    // Get the average time
    double average_time = get_average_time(elapsed_time, iterations);

    // Send the benchmark data
    send_benchmark_data(sockfd, average_time, iterations);

    // Receive the benchmark data
    receive_benchmark_data(sockfd);

    // Close the socket
    close(sockfd);

    return 0;
}