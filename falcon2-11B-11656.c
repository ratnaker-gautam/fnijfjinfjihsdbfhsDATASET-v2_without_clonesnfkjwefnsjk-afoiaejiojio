//Falcon2-11B DATASET v1.0 Category: Smart home light control ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <string.h>

#define PORT 8080
#define BACKLOG 10

int main() {
    int server_fd, new_fd, addrlen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];

    if ( ( server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0 ) {
        perror("socket failed");
        exit(1);
    }

    memset((char *)&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    if (listen(server_fd, BACKLOG) < 0) {
        perror("listen");
        exit(1);
    }

    while (1) {
        addrlen = sizeof(cli_addr);
        if ((new_fd = accept(server_fd, (struct sockaddr *)&cli_addr, &addrlen)) < 0) {
            perror("accept");
            exit(1);
        }

        while (read(new_fd, buffer, sizeof(buffer)) > 0) {
            if (strstr(buffer, "on")!= NULL) {
                write(new_fd, "Turning light on\n", 19);
            } else if (strstr(buffer, "off")!= NULL) {
                write(new_fd, "Turning light off\n", 19);
            } else if (strstr(buffer, "bright")!= NULL) {
                write(new_fd, "Increasing brightness\n", 19);
            } else if (strstr(buffer, "dim")!= NULL) {
                write(new_fd, "Decreasing brightness\n", 19);
            } else {
                write(new_fd, "Invalid command\n", 17);
            }
        }
        close(new_fd);
    }

    return 0;
}