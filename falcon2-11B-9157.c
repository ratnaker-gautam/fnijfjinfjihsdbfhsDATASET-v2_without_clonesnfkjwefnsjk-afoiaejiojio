//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

void send_message(int sockfd) {
    char message[100];
    int i;

    printf("Enter a message: ");
    for (i = 0; i < 100 && fgets(message, 100, stdin)!= NULL; i++) {
        message[i] = tolower(message[i]);
    }
    message[i] = '\0';

    send(sockfd, message, strlen(message), 0);
}

int main(int argc, char **argv) {
    int sockfd, portno;
    struct sockaddr_in server_addr;
    char buffer[100];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    if (listen(sockfd, 1) < 0) {
        perror("ERROR on listen");
        exit(1);
    }

    portno = htons(PORT);
    while (1) {
        int client_fd;
        struct sockaddr_in client_addr;
        int addrlen;

        client_fd = accept(sockfd, (struct sockaddr *)&client_addr, &addrlen);
        if (client_fd < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        send(client_fd, "Welcome to the server.\n", 20, 0);
        send_message(client_fd);
        close(client_fd);
    }

    close(sockfd);
    return 0;
}