//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <unistd.h>
#include <fcntl.h>

#define PORT 21
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE];
    int n;

    if (argc!= 3) {
        printf("Usage:./ftp_client <server_ip> <port_number>\n");
        return 0;
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error in socket creation\n");
        return 0;
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, argv[1], &serv_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
        printf("Error in connecting to server\n");
        return 0;
    }

    printf("Connected to server successfully\n");

    while (1) {
        printf("Enter command (quit to exit): ");
        fgets(buffer, BUFFER_SIZE, stdin);
        if (strncmp(buffer, "quit", 4) == 0) {
            break;
        }

        n = send(sockfd, buffer, strlen(buffer), 0);
        if (n == -1) {
            printf("Error in sending command\n");
            return 0;
        }

        memset(buffer, 0, BUFFER_SIZE);
        n = recv(sockfd, buffer, BUFFER_SIZE, 0);
        if (n == -1) {
            printf("Error in receiving response\n");
            return 0;
        }

        printf("%s", buffer);
    }

    close(sockfd);
    return 0;
}