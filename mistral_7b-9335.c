//MISTRAL-7B DATASET v1.0 Category: Email Client ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <time.h>

#define PORT 8080
#define MAXLINE 1024
#define BUFFER_SIZE 2048

struct email {
    char from[MAXLINE];
    char to[MAXLINE];
    char subject[MAXLINE];
    char body[BUFFER_SIZE];
};

int main(int argc, char const *argv[]) {
    int sockfd, new_sockfd, numbytes;
    struct sockaddr_in serv_addr, cli_addr;
    struct sockaddr_in cli_addr_storage;
    struct hostent *server;
    struct email incoming_email;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        perror("Invalid address/ Address not supported");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting");
        exit(1);
    }

    printf("Connected to email server in the post-apocalyptic wasteland\n");

    while (1) {
        memset(&incoming_email, 0, sizeof(struct email));
        numbytes = recv(sockfd, &incoming_email, sizeof(struct email), 0);

        if (numbytes < 0) {
            perror("ERROR receiving data");
            exit(1);
        }

        printf("\nFrom: %s\n", incoming_email.from);
        printf("To: %s\n", incoming_email.to);
        printf("Subject: %s\n", incoming_email.subject);
        printf("Body:\n%s\n", incoming_email.body);

        memset(&cli_addr, 0, sizeof(struct sockaddr_in));
        cli_addr.sin_family = AF_INET;
        cli_addr.sin_addr.s_addr = htonl(INADDR_ANY);
        cli_addr.sin_port = htons(0);

        int listener = socket(AF_INET, SOCK_STREAM, 0);
        bind(listener, (struct sockaddr *)&cli_addr, sizeof(cli_addr));

        listen(listener, 1);

        new_sockfd = accept(listener, NULL, NULL);

        if (new_sockfd < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        char response[100];
        memset(response, 0, 100);
        sprintf(response, "Received email from %s, sending acknowledgment", argv[1]);

        send(new_sockfd, response, strlen(response), 0);

        close(new_sockfd);
        close(listener);
    }

    close(sockfd);
    return 0;
}