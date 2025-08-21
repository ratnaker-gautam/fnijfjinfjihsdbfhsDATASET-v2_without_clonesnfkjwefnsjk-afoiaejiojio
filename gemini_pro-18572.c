//GEMINI-pro DATASET v1.0 Category: Networking ; Style: excited
// Brace yourselves, folks! Get ready for a networking extravaganza!

#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>

// A port just for us cool kids! Let's set it to 9999.
#define SERVER_PORT 9999

int main() {
    // Let's create a welcoming socket!
    int sock;
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        // Oops, looks like something went awry!
        perror("Oh no, couldn't create a socket!");
        exit(1);
    }

    // We need our socket to listen attentively, right?
    int optval = 1;
    if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) < 0) {
        // Uh-oh, couldn't set that option...
        perror("Hey, setsockopt failed!");
        exit(1);
    }

    // Let's define our server address - the virtual home for our messages.
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    // Time to bind our socket to the server address and port.
    if (bind(sock, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        // Darn, we couldn't bind the socket!
        perror("Argh, couldn't bind the socket!");
        exit(1);
    }

    // Let's start listening for connections from eager clients!
    if (listen(sock, 5) < 0) {
        // Oh fiddlesticks, couldn't start listening!
        perror("Listen failed, bummer!");
        exit(1);
    }

    // The party is on! We're ready to accept connections from the wild.
    struct sockaddr_in client_addr;
    unsigned int client_len = sizeof(client_addr);
    int client_sock;

    // Hooray! We got a client! Let's grab that connection.
    while ((client_sock = accept(sock, (struct sockaddr *) &client_addr, &client_len)) >= 0) {
        printf("Yay, a client has joined the party!\n");

        // Let's read what our client has to say.
        char buffer[256];
        int bytes_received;
        while ((bytes_received = read(client_sock, buffer, sizeof(buffer))) > 0) {
            // Oh boy, we got something from our client!
            printf("The client says: %s\n", buffer);

            // Time to send a reply back to the chatty client.
            char response[] = "Got your message! Thanks for the chat!";
            if (write(client_sock, response, strlen(response)) < 0) {
                // Oops, couldn't send the reply...
                perror("Couldn't send a reply, bummer!");
                break;
            }
        }

        // Looks like the client has left the party. Let's bid them farewell.
        printf("Ciao, client! Come visit again soon!\n");

        // Close the connection and get ready for the next party-goer.
        close(client_sock);
    }

    // Oops, something went wrong while accepting connections.
    if (client_sock < 0) {
        perror("Accept failed, party's over!");
        exit(1);
    }

    // It's been a blast! Let's clean up after ourselves.
    close(sock);
    printf("Party's over, folks! Thanks for joining the networking extravaganza!\n");
    return 0;
}