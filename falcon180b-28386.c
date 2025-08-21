//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/time.h>

#define SERVER_PORT 110
#define BUFFER_SIZE 1024
#define USERNAME "yourusername"
#define PASSWORD "yourpassword"

int main() {
    int sockfd, n;
    struct sockaddr_in serveraddr;
    char buffer[BUFFER_SIZE];
    char username[20] = "yourusername";
    char password[20] = "yourpassword";
    char response[BUFFER_SIZE];
    int auth = 0;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&serveraddr, 0, sizeof(serveraddr));

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, "127.0.0.1", &serveraddr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        memset(response, 0, BUFFER_SIZE);

        if (auth == 0) {
            n = snprintf(buffer, BUFFER_SIZE, "USER %s\r\n", username);
            send(sockfd, buffer, n, 0);

            n = read(sockfd, response, BUFFER_SIZE);

            if (strstr(response, "+OK") == NULL) {
                printf("Authentication failed\n");
                exit(1);
            }

            auth = 1;
        }

        printf("Enter command: ");
        fgets(buffer, BUFFER_SIZE, stdin);

        if (strcmp(buffer, "QUIT") == 0) {
            n = snprintf(buffer, BUFFER_SIZE, "QUIT\r\n");
            send(sockfd, buffer, n, 0);
            break;
        }

        n = send(sockfd, buffer, strlen(buffer), 0);

        if (n == -1) {
            printf("Error sending command\n");
            exit(1);
        }

        memset(response, 0, BUFFER_SIZE);

        n = read(sockfd, response, BUFFER_SIZE);

        if (n == -1) {
            printf("Error reading response\n");
            exit(1);
        }

        printf("Response: %s", response);
    }

    close(sockfd);

    return 0;
}