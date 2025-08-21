//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

void web_server()
{
    int server_fd, client_fd, portno, n;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[256];

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    memset((char *) &serv_addr, 0, sizeof(serv_addr));
    portno = 8080;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(server_fd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(server_fd, 5);

    while (1) {
        client_fd = accept(server_fd, (struct sockaddr *) &cli_addr, (socklen_t *) &n);
        if (client_fd < 0) {
            perror("accept failed");
            continue;
        }

        memset(buffer, 0, sizeof(buffer));
        n = read(client_fd, buffer, sizeof(buffer));
        if (n < 0) {
            perror("read failed");
            close(client_fd);
            continue;
        }

        printf("Request: %s\n", buffer);

        if (strcmp(buffer, "GET / HTTP/1.1\r\n") == 0) {
            FILE *fp = fopen("index.html", "r");
            if (fp == NULL) {
                printf("Error opening index.html\n");
                continue;
            }

            fseek(fp, 0, SEEK_END);
            size_t len = ftell(fp);
            rewind(fp);
            char *response = (char *) malloc(len + 100);
            if (response == NULL) {
                perror("malloc failed");
                continue;
            }

            fread(response, 1, len, fp);
            response[len] = '\0';
            fclose(fp);

            n = write(client_fd, response, strlen(response));
            if (n < 0) {
                perror("write failed");
                free(response);
                close(client_fd);
                continue;
            }

            printf("Response: %s\n", response);

            free(response);
            close(client_fd);
        } else {
            n = write(client_fd, "404 Not Found\r\n", 18);
            if (n < 0) {
                perror("write failed");
                close(client_fd);
                continue;
            }

            printf("Response: 404 Not Found\n");

            close(client_fd);
        }
    }
}

int main()
{
    web_server();

    return 0;
}