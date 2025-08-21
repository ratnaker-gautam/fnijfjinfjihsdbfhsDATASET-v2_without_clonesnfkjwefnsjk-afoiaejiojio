//Falcon-180B DATASET v1.0 Category: Firewall ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/time.h>
#include <pthread.h>

#define BUFFER_SIZE 1024
#define THREAD_COUNT 10
#define SOCKET_TIMEOUT 5

int socket_fd;
struct sockaddr_in server_addr;
int thread_count;
pthread_t threads[THREAD_COUNT];

void *process_packet(void *args) {
    char buffer[BUFFER_SIZE];
    int bytes_received;

    while (1) {
        bytes_received = recv(socket_fd, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            break;
        }

        if (strstr(buffer, "malicious_content")) {
            // Block the packet
            printf("Packet blocked: %s\n", buffer);
        } else {
            // Allow the packet
            printf("Packet allowed: %s\n", buffer);
        }
    }

    return NULL;
}

void init_socket() {
    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }
}

int main() {
    init_socket();

    thread_count = THREAD_COUNT;
    pthread_t thread_id;

    for (int i = 0; i < thread_count; i++) {
        pthread_create(&threads[i], NULL, process_packet, NULL);
    }

    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }

    close(socket_fd);
    return 0;
}