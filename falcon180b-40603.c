//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/time.h>
#include <time.h>

#define MAX_PACKET_SIZE 1024
#define SERVER_PORT 5000
#define CLIENT_PORT 5001
#define SERVER_IP "127.0.0.1"
#define BUFFER_SIZE 4096

int main(int argc, char *argv[]) {
    char buffer[BUFFER_SIZE];
    int sock, len, bytes_received;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;
    int opt = 1;
    int client_socket;
    int ret;
    char *message = "Hello from client! ";
    struct timeval tv;
    
    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);

    ret = bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (ret == -1) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    memset(buffer, 0, BUFFER_SIZE);
    len = sizeof(client_addr);
    bytes_received = recvfrom(sock, buffer, MAX_PACKET_SIZE, 0, (struct sockaddr *)&client_addr, &len);
    if (bytes_received == -1) {
        perror("recvfrom");
        exit(EXIT_FAILURE);
    }

    printf("Received message: %s\n", buffer);

    close(sock);

    return 0;
}