//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 1024
#define NUM_REQUESTS 10
#define TIMEOUT_MS 5000

void send_request(int sock, const char* host) {
    char request[64];
    snprintf(request, sizeof(request), "GET / HTTP/1.1\r\nHost: %s\r\n\r\n", host);

    send(sock, request, strlen(request), 0);
}

double get_current_time() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec + tv.tv_usec / 1000000.0;
}

size_t receive_response(int sock, char* buffer, size_t buffer_size) {
    size_t bytes_received = 0;
    while (bytes_received < buffer_size) {
        int result = recv(sock, buffer + bytes_received, buffer_size - bytes_received, 0);
        if (result <= 0) {
            break;
        }
        bytes_received += result;
    }
    return bytes_received;
}

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);

    char hostname[256];
    gethostname(hostname, sizeof(hostname));
    inet_pton(AF_INET, hostname, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr))!= 0) {
        printf("Error connecting to server\n");
        close(sock);
        return 1;
    }

    double start_time = get_current_time();
    for (int i = 0; i < NUM_REQUESTS; ++i) {
        send_request(sock, hostname);

        char buffer[BUFFER_SIZE];
        size_t bytes_received = receive_response(sock, buffer, BUFFER_SIZE);
        if (bytes_received == 0) {
            printf("Error receiving response\n");
            close(sock);
            return 1;
        }
    }

    double end_time = get_current_time();
    double total_time_ms = (end_time - start_time) * 1000.0;
    double avg_time_ms = total_time_ms / NUM_REQUESTS;

    printf("Average response time: %.2f ms\n", avg_time_ms);

    close(sock);
    return 0;
}