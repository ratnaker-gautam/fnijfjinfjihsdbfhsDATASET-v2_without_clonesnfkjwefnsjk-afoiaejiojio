//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 21
#define BUFFER_SIZE 1024

// Function to read data from server
void *read_data(void *arg) {
    int sock = *(int *) arg;
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Read data from server
    while ((bytes_read = recv(sock, buffer, BUFFER_SIZE, 0)) > 0) {
        printf("Received: %s", buffer);
    }

    // Close socket
    close(sock);

    return NULL;
}

// Function to write data to server
void *write_data(void *arg) {
    int sock = *(int *) arg;
    char buffer[BUFFER_SIZE];
    int bytes_sent;

    // Get input from user
    printf("Enter command: ");
    fgets(buffer, BUFFER_SIZE, stdin);

    // Remove newline character from input
    buffer[strcspn(buffer, "\n")] = '\0';

    // Send command to server
    bytes_sent = send(sock, buffer, strlen(buffer), 0);

    if (bytes_sent < 0) {
        printf("Error sending command\n");
        close(sock);
        return NULL;
    }

    // Close socket
    close(sock);

    return NULL;
}

int main() {
    int sock;
    pthread_t read_thread, write_thread;

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        printf("Error creating socket\n");
        return 1;
    }

    // Connect to server
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        printf("Error connecting to server\n");
        close(sock);
        return 1;
    }

    // Create threads
    pthread_create(&read_thread, NULL, read_data, &sock);
    pthread_create(&write_thread, NULL, write_data, &sock);

    // Join threads
    pthread_join(read_thread, NULL);
    pthread_join(write_thread, NULL);

    return 0;
}