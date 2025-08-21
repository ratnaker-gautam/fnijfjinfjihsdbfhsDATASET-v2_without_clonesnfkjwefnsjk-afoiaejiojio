//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 21
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int socket_fd, connect_status;
    struct sockaddr_in server_addr;
    char *ip_address = "127.0.0.1";
    int opt = 1;
    char buffer[BUFFER_SIZE];

    // create socket
    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // set options
    setsockopt(socket_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // initialize server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, ip_address, &server_addr.sin_addr);

    // connect to server
    connect_status = connect(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (connect_status == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    // send commands to server
    send(socket_fd, "USER anonymous\r\n", strlen("USER anonymous\r\n"), 0);
    send(socket_fd, "PASS anonymous@\r\n", strlen("PASS anonymous@\r\n"), 0);

    // receive response from server
    memset(buffer, 0, BUFFER_SIZE);
    recv(socket_fd, buffer, BUFFER_SIZE, 0);
    printf("Server response: %s", buffer);

    // close socket
    close(socket_fd);

    return 0;
}