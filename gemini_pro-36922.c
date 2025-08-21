//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <err.h>
#include <errno.h>

int main() {

    // Let's have a grand adventure, scanning ports like a true pirate!

    // First, we need a victim, an IP address to tickle
    char *victim = "127.0.0.1";

    // Now, let's create a socket, like a secret tunnel
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        err(1, "Socket creation failed! Looks like our ship sank!");
    }

    // Time to give our socket a destination, like a compass to the treasure
    struct sockaddr_in victim_addr;
    victim_addr.sin_family = AF_INET;
    victim_addr.sin_port = htons(80); // Let's start with the web's door
    if (inet_pton(AF_INET, victim, &victim_addr.sin_addr) != 1) {
        err(1, "Invalid IP address! Maybe we misread the map?");
    }

    // Now, let the fun begin! Connect to our victim
    if (connect(sock, (struct sockaddr *) &victim_addr, sizeof(victim_addr)) == -1) {
        err(1, "Connection failed! Did we lose our way?");
    }

    // Time to send some data, like a secret message in a bottle
    char *message = "Hello, world!\n";
    if (send(sock, message, strlen(message), 0) == -1) {
        err(1, "Data sending failed! Our message sank to the bottom of the ocean!");
    }

    // Let's see what our victim has to say, like listening for a reply from a distant friend
    char buffer[1024];
    if (recv(sock, buffer, sizeof(buffer), 0) == -1) {
        err(1, "Data receiving failed! The reply was lost in the stormy seas!");
    }

    // Finally, let's clean up our mess, like a good pirate
    printf("Response from our victim: %s\n", buffer);
    close(sock);

    return 0;
}