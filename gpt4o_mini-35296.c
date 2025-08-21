//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SERVER_PORT 110
#define MAX_BUFFER 1024
#define MAX_MESSAGE 512

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void pop3_connect(int *sock, const char *host) {
    struct sockaddr_in server_addr;
    *sock = socket(AF_INET, SOCK_STREAM, 0);
    
    if (*sock < 0) error("ERROR opening socket");
    
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(host);
    
    if (connect(*sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) 
        error("ERROR connecting to server");
}

void pop3_authenticate(int sock, const char *user, const char *pass) {
    char buffer[MAX_BUFFER];
    snprintf(buffer, sizeof(buffer), "USER %s\r\n", user);
    send(sock, buffer, strlen(buffer), 0);
    recv(sock, buffer, sizeof(buffer), 0);
    printf("%s", buffer);
    
    snprintf(buffer, sizeof(buffer), "PASS %s\r\n", pass);
    send(sock, buffer, strlen(buffer), 0);
    recv(sock, buffer, sizeof(buffer), 0);
    printf("%s", buffer);
}

void list_messages(int sock) {
    char buffer[MAX_BUFFER];
    send(sock, "LIST\r\n", 6, 0);
    
    recv(sock, buffer, sizeof(buffer), 0);
    printf("Messages in the server:\n%s", buffer);
}

void retrieve_message(int sock, int msg_num) {
    char buffer[MAX_BUFFER];
    snprintf(buffer, sizeof(buffer), "RETR %d\r\n", msg_num);
    
    send(sock, buffer, strlen(buffer), 0);
    recv(sock, buffer, sizeof(buffer), 0);
    printf("Message %d:\n%s", msg_num, buffer);
}

void quit_pop3(int sock) {
    char buffer[MAX_BUFFER];
    send(sock, "QUIT\r\n", 6, 0);
    recv(sock, buffer, sizeof(buffer), 0);
    printf("%s", buffer);
}

int main(int argc, char **argv) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <host> <username> <password>\n", argv[0]);
        exit(1);
    }
    
    const char *host = argv[1];
    const char *user = argv[2];
    const char *pass = argv[3];

    int sock;
    pop3_connect(&sock, host);
    
    char buffer[MAX_BUFFER];
    recv(sock, buffer, sizeof(buffer), 0);
    printf("%s", buffer);  // Print server response
    
    pop3_authenticate(sock, user, pass);
    
    list_messages(sock);
    
    // In a real application, you might want to parse the LIST response to get message numbers.
    // For simplicity, let's retrieve the first message, if it exists.
    retrieve_message(sock, 1);
    
    quit_pop3(sock);
    close(sock);
    
    return 0;
}