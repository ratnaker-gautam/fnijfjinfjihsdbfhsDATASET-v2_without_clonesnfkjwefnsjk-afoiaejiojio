//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_DATA_SIZE 1024

void send_data(int sock) {
    char data[MAX_DATA_SIZE];
    memset(data, 'a', MAX_DATA_SIZE);
    send(sock, data, MAX_DATA_SIZE, 0);
}

void receive_data(int sock) {
    char data[MAX_DATA_SIZE];
    memset(data, 0, MAX_DATA_SIZE);
    int bytes_received = recv(sock, data, MAX_DATA_SIZE, 0);
    printf("Received %d bytes\n", bytes_received);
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
    server_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        close(sock);
        return 1;
    }

    time_t start_time, end_time;
    double elapsed_time;

    start_time = time(NULL);
    send_data(sock);
    receive_data(sock);
    end_time = time(NULL);

    elapsed_time = difftime(end_time, start_time);
    printf("Elapsed time: %.6f seconds\n", elapsed_time);

    close(sock);
    return 0;
}