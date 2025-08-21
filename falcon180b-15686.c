//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define BACKLOG 10
#define BUFFER_SIZE 1024

void error_handling(char *message) {
    perror(message);
    exit(1);
}

int main() {
    int sd, new_sd;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // create socket
    if ((sd = socket(AF_INET, SOCK_STREAM, 0)) == 0)
        error_handling("socket failed");

    // set options on the socket
    if (setsockopt(sd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)))
        error_handling("setsockopt");

    // fill in address structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // bind
    if (bind(sd, (struct sockaddr *)&address, sizeof(address)) < 0)
        error_handling("bind failed");

    // listen
    if (listen(sd, BACKLOG) < 0)
        error_handling("listen");

    printf("Server is running on port %d\n", PORT);

    while(1) {
        // accept a new connection
        if ((new_sd = accept(sd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0)
            error_handling("accept");

        printf("New connection from %s:%d\n", inet_ntoa(address.sin_addr), ntohs(address.sin_port));

        // read from client
        char buffer[BUFFER_SIZE];
        int bytes_received;
        while((bytes_received = recv(new_sd, buffer, BUFFER_SIZE, 0)) > 0) {
            // send to all connected clients
            send(sd, buffer, bytes_received, 0);
        }

        // close the connection
        close(new_sd);
    }

    return 0;
}