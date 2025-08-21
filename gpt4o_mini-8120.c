//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void romeoClient(const char *ip_address) {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char *hello = "O, Juliet! I long to know thy thoughts!";
    char buffer[BUFFER_SIZE] = {0};

    // Initiating the Romeo's heart (client)
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("In sadness, Romeo's heart could not be formed.\n");
        return;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // Convert IPv4 and IPv6 addresses from text to binary form
    if (inet_pton(AF_INET, ip_address, &serv_addr.sin_addr) <= 0) {
        printf("Alas! The address is not valid for dear Juliet.\n");
        return;
    }

    // Connecting to Juliet (server)
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("O, cruel fate! Romeo could not reach Juliet.\n");
        return;
    }

    // Sending a message to Juliet
    send(sock, hello, strlen(hello), 0);
    printf("Romeo has sent his heart: %s\n", hello);

    // Waiting for Juliet's reply
    read(sock, buffer, BUFFER_SIZE);
    printf("Juliet's response: %s\n", buffer);

    // The end of their brief romance
    close(sock);
}

void julietServer() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    char *response = "O, Romeo! My love for thee grows ever so bright!";

    // Juliet prepares her home (server)
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Juliet's abode cannot be established in this realm.\n");
        return;
    }

    // Binding to her heart (port)
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        printf("A misfortune has befallen Juliet's embrace.\n");
        return;
    }
    
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the socket to her heart
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        printf("The foundation of Juliet's heart has crumbled.\n");
        return;
    }

    // Listening for tender words
    if (listen(server_fd, 3) < 0) {
        printf("The echoes of love shall not be found in this silence.\n");
        return;
    }

    // Romeo arrives at her door
    if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
        printf("Romeo’s arrival was thwarted by fate.\n");
        return;
    }

    // Receiving Romeo's message
    read(new_socket, buffer, BUFFER_SIZE);
    printf("Romeo has spoken: %s\n", buffer);
    
    // Sending back a response
    send(new_socket, response, strlen(response), 0);
    printf("Juliet replies with her heart: %s\n", response);

    // Parting words as tragedy approaches
    close(new_socket);
    close(server_fd);
}

int main(int argc, char const *argv[]) {
    if (fork() == 0) {
        // Child process runs Juliet's server
        julietServer();
    } else {
        // Parent process runs Romeo's client
        sleep(1); // Ensuring Juliet is up before Romeo speaks
        romeoClient("127.0.0.1");
    }
    return 0;
}