//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <fcntl.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int listen_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];

    if ((listen_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, (char *)&(int){1}, sizeof(int)) == -1) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(listen_fd, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        if ((client_fd = accept(listen_fd, (struct sockaddr *)&client_addr, sizeof(client_addr))) == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            memset(buffer, 0, BUFFER_SIZE);

            if ((recv(client_fd, buffer, BUFFER_SIZE, 0)) <= 0) {
                break;
            }

            printf("Received request: %s", buffer);

            if (strstr(buffer, "GET") == NULL) {
                break;
            }

            char *filename = strtok(buffer, " ");
            char *path = "www/";
            strcat(path, filename);

            FILE *file = fopen(path, "r");

            if (file == NULL) {
                printf("404 Not Found\n");
            } else {
                char ch;
                while ((ch = fgetc(file))!= EOF) {
                    send(client_fd, &ch, sizeof(ch), 0);
                }

                fclose(file);
            }
        }

        close(client_fd);
    }

    close(listen_fd);

    return 0;
}