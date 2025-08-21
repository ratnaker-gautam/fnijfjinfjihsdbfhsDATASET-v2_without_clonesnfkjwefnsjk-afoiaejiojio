//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>

#define SERVER "localhost"
#define PORT 110
#define USER "username"
#define PASS "password"

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[1024];
    char *token;
    char username[100];
    char password[100];
    char response[100];
    int response_code;
    int num_messages;
    int i;

    // Connect to the POP3 server
    sock = socket(AF_INET, SOCK_STREAM, 0);
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &server_addr.sin_addr);
    connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Send the USER command
    sprintf(buffer, "USER %s\r\n", USER);
    send(sock, buffer, strlen(buffer), 0);
    response_code = recv(sock, response, sizeof(response), 0);

    // Send the PASS command
    sprintf(buffer, "PASS %s\r\n", PASS);
    send(sock, buffer, strlen(buffer), 0);
    response_code = recv(sock, response, sizeof(response), 0);

    // Get the number of messages
    sprintf(buffer, "STAT\r\n");
    send(sock, buffer, strlen(buffer), 0);
    response_code = recv(sock, response, sizeof(response), 0);
    num_messages = atoi(response);

    // Loop through each message
    for (i = 1; i <= num_messages; i++) {
        // Get the message size
        sprintf(buffer, "LIST %d\r\n", i);
        send(sock, buffer, strlen(buffer), 0);
        response_code = recv(sock, response, sizeof(response), 0);
        token = strtok(response, " ");
        while (token!= NULL) {
            if (isdigit(token[0])) {
                num_messages = atoi(token);
            }
            token = strtok(NULL, " ");
        }

        // Get the message header
        sprintf(buffer, "RETR %d\r\n", i);
        send(sock, buffer, strlen(buffer), 0);
        response_code = recv(sock, buffer, sizeof(buffer), 0);
        printf("Message %d:\n", i);
        printf("%s\n", buffer);
    }

    // Close the connection
    close(sock);
    return 0;
}