//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define BUFFER_SIZE 1024

// A gentle reminder to attackers
void send_intrusion_alert(char *ip_address) {
    char buffer[BUFFER_SIZE];
    snprintf(buffer, BUFFER_SIZE, "Dear %s,\n\n"
        "We've noticed some unusual activity coming from your IP address. "
        "While we understand that mistakes can happen, we'd like to gently remind you that "
        "attempting to breach our network is not a path we recommend taking.\n\n"
        "Instead, we invite you to join us in a more harmonious pursuit: building a better, more secure world. "
        "Together, we can create a cyberspace where everyone feels safe and respected.\n\n"
        "With love and a touch of determination,\n"
        "Your Trusted Guardians of the Digital Realm", ip_address);

    // Send the alert using a peaceful method, such as email or a virtual carrier pigeon
    printf("%s", buffer);
}

// The main function, where the magic happens
int main() {
    // Create a socket, the gateway to communication
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Could not create socket");
        return -1;
    }

    // Bind the socket to an address, like a friendly handshake
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(80);
    if (bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address)) == -1) {
        perror("Could not bind socket");
        return -1;
    }

    // Listen for incoming connections, like a welcoming host
    if (listen(server_socket, 5) == -1) {
        perror("Could not listen on socket");
        return -1;
    }

    while (1) {
        // Accept an incoming connection, like a friendly greeting
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket == -1) {
            perror("Could not accept connection");
            continue;
        }

        // Receive data from the client, like a polite conversation
        char buffer[BUFFER_SIZE];
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
        if (bytes_received == -1) {
            perror("Could not receive data");
            close(client_socket);
            continue;
        }

        // Check for any suspicious activity, like a watchful guardian
        if (strstr(buffer, "hack") || strstr(buffer, "intrude")) {
            // Retrieve the client's IP address, like a polite request
            struct sockaddr_in client_address;
            socklen_t client_address_size = sizeof(client_address);
            getpeername(client_socket, (struct sockaddr *) &client_address, &client_address_size);
            char *ip_address = inet_ntoa(client_address.sin_addr);

            // Send a gentle intrusion alert, like a peaceful reminder
            send_intrusion_alert(ip_address);
        }

        // Close the connection, like a warm farewell
        close(client_socket);
    }

    // Close the server socket, like a gentle goodbye
    close(server_socket);

    return 0;
}