//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Because who needs boring old "socket" when you can have "socker"?
int socker_create(void) {
    return socket(AF_INET, SOCK_STREAM, 0);
}

// Instead of "bind", how about we "bind-a-ling"?
int socker_bind(int socker, struct sockaddr *address) {
    return bind(socker, address, sizeof(*address));
}

// Why bother with "listen" when you can just "listerine"?
int socker_listen(int socker, int backlog) {
    return listen(socker, backlog);
}

// Forget "accept", let's just "acceptance" this connection!
int socker_accept(int socker) {
    return accept(socker, NULL, NULL);
}

int main(void) {
    // Create a socker (see, I told you it was a real word!)
    int socker = socker_create();
    if (socker < 0) {
        perror("Socker creation failed, oh noes!");
        return 1;
    }

    // Bind-a-ling the socker to a fancy IP address
    struct sockaddr_in address = {
        .sin_family = AF_INET,
        .sin_port = htons(8080),
        .sin_addr.s_addr = INADDR_ANY
    };
    socker_bind(socker, &address);

    // Listerine the socker, we're ready for connections!
    socker_listen(socker, 5);

    // Acceptance the first connection that comes along
    int client_socker = socker_accept(socker);
    if (client_socker < 0) {
        perror("Acceptance failed, oh dear!");
        return 1;
    }

    // Now we're in a connection, let's send some data!
    char message[] = "Hello, client-side friend!";
    send(client_socker, message, strlen(message), 0);

    // And receive some data back, because two-way communication is key!
    char buffer[1024];
    recv(client_socker, buffer, 1024, 0);
    printf("Client said: %s\n", buffer);

    // Close the socker, and the connection
    close(socker);
    close(client_socker);

    return 0;
}