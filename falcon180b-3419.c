//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX 100
#define PORT 8080
#define SA struct sockaddr

int main(int argc, char *argv[]) {
    int opt = 1;
    int sd, new_sd;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[MAX];

    sd = socket(AF_INET, SOCK_STREAM, 0);

    if (sd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(sd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(sd, (SA *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sd, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("The server is running...\n");

    while (1) {
        new_sd = accept(sd, (SA *)&address, &addrlen);

        if (new_sd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("New connection, socket fd is %d\n", new_sd);

        if (fork() == 0) {
            close(sd);

            while (1) {
                memset(buffer, 0, sizeof(buffer));
                recv(new_sd, buffer, MAX, 0);

                if (strcmp(buffer, "off") == 0) {
                    system("gpio write 18 0");
                    send(new_sd, "Lights off", strlen("Lights off"), 0);
                } else if (strcmp(buffer, "on") == 0) {
                    system("gpio write 18 1");
                    send(new_sd, "Lights on", strlen("Lights on"), 0);
                }
            }

            close(new_sd);
            exit(EXIT_SUCCESS);
        } else {
            close(new_sd);
        }
    }

    return 0;
}