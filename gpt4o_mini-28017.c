//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define NUM_PROCESSES 4

void perform_computation(int client_socket) {
    // Simulated computation task
    srand(time(NULL));
    int sum = 0;
    for (int i = 0; i < 1000000; i++) {
        sum += rand() % 100;
    }
    // Send result back to the client
    send(client_socket, &sum, sizeof(sum), 0);
}

void start_server() {
    int server_fd, client_socket;
    struct sockaddr_in address;
    socklen_t addrlen = sizeof(address);
    
    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Bind to the port
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening
    if (listen(server_fd, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        client_socket = accept(server_fd, (struct sockaddr *)&address, &addrlen);
        if (client_socket < 0) {
            perror("accept failed");
            continue;
        }
        perform_computation(client_socket);
        close(client_socket);
    }
}

void start_client() {
    int client_socket;
    struct sockaddr_in address;
    int sum;

    if ((client_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation error");
        return;
    }

    address.sin_family = AF_INET;
    address.sin_port = htons(PORT);

    if (inet_pton(AF_INET, "127.0.0.1", &address.sin_addr) <= 0) {
        perror("invalid address");
        return;
    }

    if (connect(client_socket, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("connection failed");
        return;
    }

    // Receive result
    recv(client_socket, &sum, sizeof(sum), 0);
    printf("Received sum: %d\n", sum);
    close(client_socket);
}

int main() {
    pid_t pid;
    time_t start_time, end_time;

    // Start server in a separate process
    if ((pid = fork()) == 0) {
        start_server();
        exit(0);
    }

    // Give server some time to start
    sleep(1);
    
    // Start benchmarking by starting clients
    time(&start_time);
    
    for (int i = 0; i < NUM_PROCESSES; i++) {
        if (fork() == 0) {
            start_client();
            exit(0);
        }
    }

    // Wait for all child processes to finish
    for (int i = 0; i < NUM_PROCESSES; i++)
        wait(NULL);

    time(&end_time);
    double elapsed = difftime(end_time, start_time);
    printf("Benchmark completed in %.2f seconds\n", elapsed);

    return 0;
}