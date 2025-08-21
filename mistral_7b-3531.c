//MISTRAL-7B DATASET v1.0 Category: Simple Web Server ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>

char buf[1024];
char *root = "./www/";
int port = 8080;

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int sockfd, newsockfd, client_sockfd;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) error("ERROR opening socket");

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(port);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0)
        error("ERROR on binding");

    listen(sockfd, 5);
    printf("Listening on port %d...\n", port);

    while (1) {
        clilen = sizeof(cli_addr);
        client_sockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (client_sockfd < 0) error("ERROR on accept");

        read(client_sockfd, buf, 1024);
        printf("%s\n", buf);

        char *method = strtok(buf, " ");
        char *path = strtok(NULL, " ");

        if (strcmp(method, "GET") == 0) {
            char filepath[256];
            strcpy(filepath, root);
            strcat(filepath, path);

            FILE *fp = fopen(filepath, "rb");
            if (fp == NULL) {
                write(client_sockfd, "HTTP/1.1 404 Not Found\r\n\r\n", 17);
                close(client_sockfd);
                continue;
            }

            fseek(fp, 0, SEEK_END);
            long file_size = ftell(fp);
            rewind(fp);

            write(client_sockfd, "HTTP/1.1 200 OK\r\n\r\n", 15);
            write(client_sockfd, "Content-Type: text/html\r\n\r\n", 19);
            write(client_sockfd, "Connection: close\r\n\r\n", 14);

            char *buffer = malloc(file_size);
            fread(buffer, 1, file_size, fp);
            write(client_sockfd, buffer, file_size);
            free(buffer);
            fclose(fp);
        }

        close(client_sockfd);
    }

    close(sockfd);
    return 0;
}