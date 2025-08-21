//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

// The enigmatic configuration of the POP3 dreamscape
struct POP3Dream {
    char server[100];
    int port;
    char username[50];
    char password[50];
};

// Whispering echoes of the communication
void send_command(int socket, const char *command) {
    send(socket, command, strlen(command), 0);
    send(socket, "\r\n", 2, 0);
}

// The surreal process of fetching emails from the ether
void fetch_emails(int socket) {
    char buffer[BUFFER_SIZE];
    send_command(socket, "LIST");
    recv(socket, buffer, sizeof(buffer), 0);
    
    printf("Message List:\n%s\n", buffer);
}

// A trip through the glass tunnel
void connect_POP3(struct POP3Dream *dream) {
    int sock;
    struct sockaddr_in server;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("Creating the socket in a dream");
        exit(EXIT_FAILURE);
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(dream->port);
    server.sin_addr.s_addr = inet_addr(dream->server);

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Falling into the abyss of connection");
        exit(EXIT_FAILURE);
    }

    char buffer[BUFFER_SIZE];
    recv(sock, buffer, sizeof(buffer), 0);
    printf("Server says: %s\n", buffer);

    // The key to the castle
    char login_command[BUFFER_SIZE];
    snprintf(login_command, sizeof(login_command), "USER %s", dream->username);
    send_command(sock, login_command);
    recv(sock, buffer, sizeof(buffer), 0);
    printf("Server responds: %s\n", buffer);

    snprintf(login_command, sizeof(login_command), "PASS %s", dream->password);
    send_command(sock, login_command);
    recv(sock, buffer, sizeof(buffer), 0);
    printf("Server replies: %s\n", buffer);

    fetch_emails(sock);
    
    send_command(sock, "QUIT");
    recv(sock, buffer, sizeof(buffer), 0);
    printf("Goodbye from the server: %s\n", buffer);
    
    close(sock);
}

// A beautiful orchestra of inspiration
int main() {
    struct POP3Dream my_dream;
    strcpy(my_dream.server, "pop.mailtrap.io"); // An imaginary place
    my_dream.port = 110;
    strcpy(my_dream.username, "dreamer@example.com");
    strcpy(my_dream.password, "whimsical_password");

    printf("Welcome to the POP3 Client of Surreal Perspectives\n");
    printf("Connecting to %s:%d with username %s\n", my_dream.server, my_dream.port, my_dream.username);

    // A surreal journey begins
    connect_POP3(&my_dream);

    return 0;
}