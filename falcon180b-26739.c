//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define BUFFER_SIZE 1024
#define SERVER_PORT 8080
#define SERVER_IP "127.0.0.1"

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr;
    char send_buffer[BUFFER_SIZE];
    char recv_buffer[BUFFER_SIZE];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error: socket creation failed\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error: connection failed\n");
        exit(1);
    }

    while (1) {
        printf("Enter a message to send: ");
        if (fgets(send_buffer, BUFFER_SIZE, stdin) == NULL) {
            printf("Error: input error\n");
            break;
        }
        send_buffer[strcspn(send_buffer, "\n")] = '\0';
        n = send(sockfd, send_buffer, strlen(send_buffer), 0);
        if (n == -1) {
            printf("Error: send error\n");
            break;
        }

        memset(recv_buffer, 0, BUFFER_SIZE);
        n = recv(sockfd, recv_buffer, BUFFER_SIZE, 0);
        if (n == -1) {
            printf("Error: recv error\n");
            break;
        }
        printf("Received message: %s\n", recv_buffer);
    }

    close(sockfd);
    return 0;
}