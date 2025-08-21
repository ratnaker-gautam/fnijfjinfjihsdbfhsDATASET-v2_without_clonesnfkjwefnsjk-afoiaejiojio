//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define MAX_OPTIONS 3

int votes[MAX_OPTIONS] = {0};
pthread_mutex_t lock;

void *handle_client(void *client_socket) {
    int sock = *(int *)client_socket;
    char buffer[1024];
    int option;

    // Send voting options to client
    const char *options = "Vote for:\n1. Option A\n2. Option B\n3. Option C\nEnter your choice (1-3): ";
    send(sock, options, strlen(options), 0);

    // Receive vote from client
    recv(sock, buffer, sizeof(buffer), 0);
    option = atoi(buffer);

    if (option >= 1 && option <= MAX_OPTIONS) {
        pthread_mutex_lock(&lock);
        votes[option - 1]++;
        pthread_mutex_unlock(&lock);
        const char *confirmation = "Vote recorded!\n";
        send(sock, confirmation, strlen(confirmation), 0);
    } else {
        const char *error_msg = "Invalid option. Vote not recorded.\n";
        send(sock, error_msg, strlen(error_msg), 0);
    }

    close(sock);
    return NULL;
}

void start_voting_server() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Initialize mutex
    pthread_mutex_init(&lock, NULL);

    // Create socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Voting server is running on port %d\n", PORT);

    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        pthread_t thread_id;
        if (pthread_create(&thread_id, NULL, handle_client, (void *)&new_socket) != 0) {
            perror("Thread creation failed");
        }
        pthread_detach(thread_id); // Detach thread to prevent memory leaks
    }

    // Cleanup
    pthread_mutex_destroy(&lock);
    close(server_fd);
}

void print_results() {
    printf("Voting Results:\n");
    printf("Option A: %d votes\n", votes[0]);
    printf("Option B: %d votes\n", votes[1]);
    printf("Option C: %d votes\n", votes[2]);
}

int main(int argc, char const *argv[]) {
    if (fork() == 0) {
        // This is the child process for voting server
        start_voting_server();
    } else {
        // Give some time for the server to start
        sleep(2);
        print_results();  // Here we just print, you might want to save it or manipulate as needed
    }
    return 0;
}