//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>

int main() {
    int server_fd, new_socket, valread, valwrite;
    struct sockaddr_in server_addr, client_addr;
    char buffer[256];

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(1234);

    bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr));

    listen(server_fd, 5);

    while (1) {
        new_socket = accept(server_fd, (struct sockaddr*)&client_addr, (socklen_t*)&valread);

        if (new_socket < 0) {
            perror("accept");
            exit(1);
        }

        printf("New client connected: %s\n", inet_ntoa(client_addr.sin_addr));

        while (1) {
            valwrite = read(new_socket, buffer, sizeof(buffer));

            if (valwrite < 0) {
                perror("read");
                exit(1);
            }

            printf("Received: %s\n", buffer);

            valwrite = write(new_socket, buffer, sizeof(buffer));

            if (valwrite < 0) {
                perror("write");
                exit(1);
            }

            printf("Sent: %s\n", buffer);

            if (strcmp(buffer, "quit") == 0)
                break;
        }

        close(new_socket);
    }

    close(server_fd);

    return 0;
}