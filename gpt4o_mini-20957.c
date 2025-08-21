//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 110
#define MAX_MSG 255

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int create_socket(const char *hostname) {
    int sockfd;
    struct sockaddr_in serv_addr;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
        error("ERROR opening socket");

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, hostname, &serv_addr.sin_addr) <= 0) {
        fprintf(stderr, "Invalid address: %s\n", hostname);
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        error("Connection Failed");

    return sockfd;
}

void send_command(int sockfd, const char *cmd, char *response, size_t resp_size) {
    send(sockfd, cmd, strlen(cmd), 0);
    send(sockfd, "\r\n", 2, 0);
    recv(sockfd, response, resp_size - 1, 0);
    response[resp_size - 1] = '\0'; // Null-terminate
}

void get_messages(int sockfd) {
    char response[MAX_MSG];

    send_command(sockfd, "USER your_username", response, sizeof(response));
    printf("%s\n", response);
    send_command(sockfd, "PASS your_password", response, sizeof(response));
    printf("%s\n", response);
    send_command(sockfd, "LIST", response, sizeof(response));
    printf("%s\n", response);

    char msg_command[MAX_MSG];
    int msg_count, msg_size;
    char *token = strtok(response, "\n");
    while (token != NULL) {
        if (sscanf(token, "%d %d", &msg_count, &msg_size) == 2) {
            snprintf(msg_command, sizeof(msg_command), "RETR %d", msg_count);
            send_command(sockfd, msg_command, response, sizeof(response));
            printf("%s\n", response);
        }
        token = strtok(NULL, "\n");
    }

    send_command(sockfd, "QUIT", response, sizeof(response));
    printf("%s\n", response);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <POP3 server>\n", argv[0]);
        exit(1);
    }

    const char *hostname = argv[1];
    int sockfd = create_socket(hostname);
    
    char welcome[MAX_MSG];
    recv(sockfd, welcome, sizeof(welcome) - 1, 0);
    welcome[MAX_MSG - 1] = '\0'; // Null-terminate
    printf("Server: %s\n", welcome);

    get_messages(sockfd);

    close(sockfd);
    return 0;
}