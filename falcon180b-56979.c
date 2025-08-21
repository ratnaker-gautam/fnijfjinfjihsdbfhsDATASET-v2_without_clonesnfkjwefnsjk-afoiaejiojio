//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <time.h>

#define PORT 8080
#define BACKLOG 10

int main() {
    int sd, new_sd, valread, sd2;
    struct sockaddr_in address;
    socklen_t addr_size;
    char buffer[1025];
    int opt = 1;
    char *message = "Welcome to the server!";
    time_t seconds = time(NULL);
    struct tm *tm = localtime(&seconds);
    char timestr[80];
    strftime(timestr, 80, "%Y-%m-%d %H:%M:%S", tm);

    // create socket
    sd = socket(AF_INET, SOCK_STREAM, 0);
    if (sd == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // set options on the socket
    if (setsockopt(sd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // bind the socket
    if (bind(sd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // listen for incoming connections
    if (listen(sd, BACKLOG) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        // accept a connection
        addr_size = sizeof(address);
        new_sd = accept(sd, (struct sockaddr *)&address, &addr_size);
        if (new_sd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // send welcome message to client
        send(new_sd, message, strlen(message), 0);

        // receive message from client
        memset(buffer, 0, sizeof(buffer));
        valread = read(new_sd, buffer, sizeof(buffer));
        if (valread <= 0) {
            close(new_sd);
            continue;
        }

        // send current date and time to client
        sprintf(buffer, "Current date and time: %s\n", timestr);
        send(new_sd, buffer, strlen(buffer), 0);

        // close connection
        close(new_sd);
    }

    return 0;
}