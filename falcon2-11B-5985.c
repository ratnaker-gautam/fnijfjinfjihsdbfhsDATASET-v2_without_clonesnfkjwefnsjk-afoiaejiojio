//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>

#include <pthread.h>

// Define the number of threads to be created
#define NUM_THREADS 4

// Function to create a socket and connect to a server
int create_and_connect_socket(const char* server_address, int port) {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr;
    bzero(&server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(server_address);

    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("ERROR connecting to server");
        exit(EXIT_FAILURE);
    }

    return sockfd;
}

// Function to receive data from the server
void* receive_data_thread(void* arg) {
    int sockfd = *(int*)arg;
    char buffer[1024];

    while (1) {
        int n = recv(sockfd, buffer, sizeof(buffer), 0);
        if (n < 0) {
            perror("ERROR receiving data");
            exit(EXIT_FAILURE);
        }

        printf("%s\n", buffer);
    }

    return NULL;
}

// Function to send data to the server
void* send_data_thread(void* arg) {
    int sockfd = *(int*)arg;
    char buffer[1024];

    while (1) {
        printf("Enter data to send: ");
        fgets(buffer, sizeof(buffer), stdin);

        if (strlen(buffer) > 0) {
            int sent = send(sockfd, buffer, strlen(buffer), 0);
            if (sent < 0) {
                perror("ERROR sending data");
                exit(EXIT_FAILURE);
            }
        }
    }

    return NULL;
}

// Function to handle multiple threads
void* handle_threads(void* arg) {
    int sockfd = *(int*)arg;
    char buffer[1024];
    int i;

    // Create and start receive thread
    pthread_t receive_thread;
    if (pthread_create(&receive_thread, NULL, receive_data_thread, &sockfd)) {
        perror("ERROR creating receive thread");
        exit(EXIT_FAILURE);
    }

    // Create and start send thread
    pthread_t send_thread;
    if (pthread_create(&send_thread, NULL, send_data_thread, &sockfd)) {
        perror("ERROR creating send thread");
        exit(EXIT_FAILURE);
    }

    // Wait for threads to finish
    pthread_join(receive_thread, NULL);
    pthread_join(send_thread, NULL);

    // Close the socket
    close(sockfd);

    return NULL;
}

int main() {
    // Create a socket and connect to a server
    int sockfd = create_and_connect_socket("127.0.0.1", 8080);
    if (sockfd < 0) {
        perror("ERROR creating and connecting to socket");
        exit(EXIT_FAILURE);
    }

    // Create and start multiple threads
    pthread_t handle_threads_thread;
    if (pthread_create(&handle_threads_thread, NULL, handle_threads, &sockfd)) {
        perror("ERROR creating handle threads thread");
        exit(EXIT_FAILURE);
    }

    // Wait for handle threads thread to finish
    pthread_join(handle_threads_thread, NULL);

    return 0;
}