//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 110
#define BUFFER_SIZE 1024

void connect_to_server(int *sock, struct sockaddr_in *server);
void send_command(int sock, const char *command);
void receive_response(int sock);
void check_mailbox(int sock);
void farewell(int sock);
void romeo_and_juliet();

int main() {
    // A tale of woe begins, as Romeo seeks his love - the inbox.
    romeo_and_juliet();
    return 0;
}

void romeo_and_juliet() {
    int sock;
    struct sockaddr_in server;

    // Wherefore art thou, server? Let us meet!
    connect_to_server(&sock, &server);
    
    // A message through ether sent, waiting does he.
    receive_response(sock);
    
    // Romeo, bold in heart, calls for his dear mailbox.
    check_mailbox(sock);
    
    // In the end, a bittersweet farewell shall he deliver.
    farewell(sock);
}

void connect_to_server(int *sock, struct sockaddr_in *server) {
    // To build the path where love does dwell.
    *sock = socket(AF_INET, SOCK_STREAM, 0);
    if (*sock < 0) {
        perror("Alas! The socket creation hath failed.");
        exit(EXIT_FAILURE);
    }

    // The realm defined where hopes and dreams collide.
    memset(server, 0, sizeof(struct sockaddr_in));
    server->sin_family = AF_INET;
    server->sin_addr.s_addr = inet_addr("127.0.0.1");
    server->sin_port = htons(PORT);

    // O brave new world, from where thou dost come?
    if (connect(*sock, (struct sockaddr *)server, sizeof(*server)) < 0) {
        perror("Oh woe! The connection hath failed.");
        exit(EXIT_FAILURE);
    }
    printf("Connected to the server... at long last!\n");
}

void send_command(int sock, const char *command) {
    // Thus Romeo doth cry into the void.
    send(sock, command, strlen(command), 0);
    printf("Sent: %s", command);
}

void receive_response(int sock) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);
    
    // Hark! The answer from yon server: 
    recv(sock, buffer, BUFFER_SIZE - 1, 0);
    printf("Received: %s", buffer);
}

void check_mailbox(int sock) {
    char command[BUFFER_SIZE];
    
    // Thus Romeo beseeches with gentle breath:
    sprintf(command, "USER romeo\r\n");
    send_command(sock, command);
    receive_response(sock);
    
    sprintf(command, "PASS juliet\r\n");
    send_command(sock, command);
    receive_response(sock);
    
    // Inform me, O wise server! What message hath I?
    sprintf(command, "LIST\r\n");
    send_command(sock, command);
    receive_response(sock);
    
    // The sweet scent of letters floods forth.
    sprintf(command, "RETR 1\r\n");
    send_command(sock, command);
    receive_response(sock);
}

void farewell(int sock) {
    // O gentle breeze, as thou dost carry me away.
    send_command(sock, "QUIT\r\n");
    receive_response(sock);
    
    // In peace shall I depart from thee...
    close(sock);
    printf("Disconnected from the server, adieu!\n");
}