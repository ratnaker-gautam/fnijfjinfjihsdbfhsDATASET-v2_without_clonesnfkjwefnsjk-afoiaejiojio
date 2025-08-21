//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define POP3_PORT 110
#define POP3_USER "user"
#define POP3_PASSWORD "password"
#define POP3_SERVER "pop3.example.com"

int connect_to_server(int sockfd, const char *server, int port) {
    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    inet_pton(AF_INET, server, &serv_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error: Unable to connect to %s:%d\n", server, port);
        return -1;
    }
    return 0;
}

int authenticate(int sockfd, const char *username, const char *password) {
    char buffer[BUFFER_SIZE];
    sprintf(buffer, "USER %s\r\n", username);
    send(sockfd, buffer, strlen(buffer), 0);
    memset(buffer, 0, BUFFER_SIZE);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    if (strstr(buffer, "+OK") == NULL) {
        printf("Error: Authentication failed\n");
        return -1;
    }
    sprintf(buffer, "PASS %s\r\n", password);
    send(sockfd, buffer, strlen(buffer), 0);
    memset(buffer, 0, BUFFER_SIZE);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    if (strstr(buffer, "+OK") == NULL) {
        printf("Error: Authentication failed\n");
        return -1;
    }
    return 0;
}

int retrieve_message(int sockfd, int message_number) {
    char buffer[BUFFER_SIZE];
    sprintf(buffer, "RETR %d\r\n", message_number);
    send(sockfd, buffer, strlen(buffer), 0);
    memset(buffer, 0, BUFFER_SIZE);
    while (recv(sockfd, buffer, BUFFER_SIZE, 0) > 0) {
        if (strstr(buffer, ".")!= NULL) {
            printf("Message %d:\n", message_number);
            printf("%s", buffer);
        }
    }
    return 0;
}

int main() {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error: Unable to create socket\n");
        return -1;
    }

    if (connect_to_server(sockfd, POP3_SERVER, POP3_PORT) < 0) {
        close(sockfd);
        return -1;
    }

    if (authenticate(sockfd, POP3_USER, POP3_PASSWORD) < 0) {
        close(sockfd);
        return -1;
    }

    retrieve_message(sockfd, 1);

    close(sockfd);
    return 0;
}