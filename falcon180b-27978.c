//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define MAX_COMMANDS 10

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char sendbuffer[BUFFER_SIZE];
    char recvbuffer[BUFFER_SIZE];
    int opt = 1;
    char username[50] = "";
    char password[50] = "";
    int command_count = 0;
    char commands[MAX_COMMANDS][BUFFER_SIZE] = {""};

    if(argc < 4) {
        printf("Usage: %s <server_ip> <port_number> <username> <password>\n", argv[0]);
        return 1;
    }

    strcpy(username, argv[2]);
    strcpy(password, argv[3]);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if(sockfd == 0) {
        perror("socket failed");
        exit(errno);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(atoi(argv[1]));
    inet_pton(AF_INET, argv[1], &serv_addr.sin_addr);

    if(connect(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect failed");
        exit(errno);
    }

    printf("Connected to server\n");

    // Send USER command
    sprintf(sendbuffer, "USER %s\r\n", username);
    send(sockfd, sendbuffer, strlen(sendbuffer), 0);
    recv(sockfd, recvbuffer, BUFFER_SIZE, 0);

    // Send PASS command
    sprintf(sendbuffer, "PASS %s\r\n", password);
    send(sockfd, sendbuffer, strlen(sendbuffer), 0);
    recv(sockfd, recvbuffer, BUFFER_SIZE, 0);

    // Send LIST command
    sprintf(sendbuffer, "LIST\r\n");
    send(sockfd, sendbuffer, strlen(sendbuffer), 0);
    recv(sockfd, recvbuffer, BUFFER_SIZE, 0);

    while(recv(sockfd, recvbuffer, BUFFER_SIZE, 0) > 0) {
        if(command_count >= MAX_COMMANDS) {
            printf("Maximum number of commands reached\n");
            break;
        }
        strcpy(commands[command_count], recvbuffer);
        command_count++;
    }

    close(sockfd);

    return 0;
}