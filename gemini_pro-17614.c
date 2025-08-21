//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// The main function, where the magic happens
int main(int argc, char **argv) {
    // Let's create a sockethat can wear fancy socks!
    int listening_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listening_socket == -1) {
        printf("Oops, could not create a socketh! Maybe it's sock-shy?\n");
        return 1;
    }
    // Now let's give our socketh a snazzy address!
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(8080); // 8080 is a popular port for web servers
    server_address.sin_addr.s_addr = INADDR_ANY; // INADDR_ANY means "any address"
    // Bind the socketh to the address, like tying a socketh to a foot
    if (bind(listening_socket, (struct sockaddr *) &server_address, sizeof(server_address)) == -1) {
        printf("Darn, could not bind the socketh to the address! Maybe it's too tight?\n");
        return 1;
    }
    // Now let's listen for incoming connections, like a waiter waiting for customers
    if (listen(listening_socket, 10) == -1) { // 10 is the maximum number of connections to queue
        printf("Oh no, could not listen for connections! Maybe the socketh is deaf?\n");
        return 1;
    }
    // Time to accept incoming connections, like a bouncer checking IDs
    while (1) {
        struct sockaddr_in client_address;
        socklen_t client_address_size = sizeof(client_address);
        int client_socket = accept(listening_socket, (struct sockaddr *) &client_address, &client_address_size);
        if (client_socket == -1) {
            printf("Oops, could not accept a connection! Maybe the bouncer is on a break?\n");
            continue;
        }
        // We have a connection! Let's serve up some web pages, like a chef cooking up a feast
        char request[1024];
        int bytes_received = recv(client_socket, request, 1024, 0);
        if (bytes_received == -1) {
            printf("Darn, could not receive a request! Maybe the chef is out of ingredients?\n");
            continue;
        }
        // Let's pretend we have some fancy web pages and serve up the "index.html" page
        char response[] = "HTTP/1.1 200 OK\nContent-Type: text/html\n\n<h1>Hello, web!</h1>";
        int bytes_sent = send(client_socket, response, strlen(response), 0);
        if (bytes_sent == -1) {
            printf("Oh no, could not send a response! Maybe the waiter is clumsy?\n");
            continue;
        }
        // All done! Let's close the connection, like a waiter clearing a table
        close(client_socket);
    }
    // Close the listening socketh, like taking off your socks at the end of the day
    close(listening_socket);
    return 0;
}