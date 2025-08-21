//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/time.h>
#include <time.h>
#include <pthread.h>

// Function to calculate the current time in microseconds
long long int get_current_time_us() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (tv.tv_sec * 1000000 + tv.tv_usec);
}

// Function to send a packet
void* send_packet(void* arg) {
    int sock = *(int*)arg;
    char* data = "Hello, World!";
    int len = strlen(data);

    while(1) {
        send(sock, data, len, 0);
        usleep(100000); // Sleep for 100ms
    }

    return NULL;
}

// Function to receive a packet
void* receive_packet(void* arg) {
    int sock = *(int*)arg;
    char buffer[1024];

    while(1) {
        memset(buffer, 0, sizeof(buffer));
        int bytes_received = recv(sock, buffer, sizeof(buffer), 0);

        if(bytes_received <= 0) {
            break;
        }

        printf("Received: %s\n", buffer);
    }

    return NULL;
}

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if(server_socket == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if(connect(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        return 1;
    }

    pthread_t send_thread, receive_thread;
    pthread_create(&send_thread, NULL, send_packet, &server_socket);
    pthread_create(&receive_thread, NULL, receive_packet, &server_socket);

    while(1) {
        usleep(100000); // Sleep for 100ms
    }

    return 0;
}