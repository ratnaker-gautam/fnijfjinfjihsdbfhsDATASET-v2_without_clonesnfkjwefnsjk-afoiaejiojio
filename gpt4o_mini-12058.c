//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAX_BUFFER 1024
#define POP3_PORT 110

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int connect_to_server(const char *server) {
    int sockfd;
    struct sockaddr_in serv_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) 
        error("ERROR opening socket");

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(POP3_PORT);
    if (inet_pton(AF_INET, server, &serv_addr.sin_addr) <= 0) 
        error("ERROR invalid address");

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) 
        error("ERROR connecting");

    return sockfd;
}

void send_command(int sockfd, const char *cmd, char *response) {
    write(sockfd, cmd, strlen(cmd));
    write(sockfd, "\r\n", 2);
    
    // Receive response
    memset(response, 0, MAX_BUFFER);
    read(sockfd, response, MAX_BUFFER);
}

void authenticate(int sockfd, const char *user, const char *pass) {
    char response[MAX_BUFFER];

    printf("Authenticating...\n");
    send_command(sockfd, "USER", response);
    send_command(sockfd, user, response);
    printf("%s", response);

    send_command(sockfd, "PASS", response);
    send_command(sockfd, pass, response);
    printf("%s", response);
}

void list_messages(int sockfd) {
    char response[MAX_BUFFER];

    send_command(sockfd, "LIST", response);
    printf("Messages:\n%s", response);
}

void fetch_message(int sockfd, int msg_num) {
    char response[MAX_BUFFER];
    char cmd[MAX_BUFFER];

    snprintf(cmd, sizeof(cmd), "TOP %d 0", msg_num);
    send_command(sockfd, cmd, response);
    printf("Message %d:\n%s", msg_num, response);
}

void delete_message(int sockfd, int msg_num) {
    char response[MAX_BUFFER];
    char cmd[MAX_BUFFER];

    snprintf(cmd, sizeof(cmd), "DELE %d", msg_num);
    send_command(sockfd, cmd, response);
    printf("Deleting message %d...\n%s", msg_num, response);
}

void quit_session(int sockfd) {
    char response[MAX_BUFFER];

    send_command(sockfd, "QUIT", response);
    printf("Session ended.\n%s", response);
}

int main(int argc, char *argv[]) {
    int sockfd;
    char response[MAX_BUFFER];

    if (argc != 4) {
        fprintf(stderr, "Usage: %s <server> <username> <password>\n", argv[0]);
        exit(1);
    }

    sockfd = connect_to_server(argv[1]);
    
    // Receive server greeting
    memset(response, 0, MAX_BUFFER);
    read(sockfd, response, MAX_BUFFER);
    printf("Server: %s", response);

    // Authenticate user
    authenticate(sockfd, argv[2], argv[3]);

    // List messages
    list_messages(sockfd);

    // Fetch messages 1 and ask for deletion
    int msg_num;
    printf("Enter message number to fetch and delete (-1 to exit): ");
    while (scanf("%d", &msg_num) && msg_num != -1) {
        fetch_message(sockfd, msg_num);
        printf("Delete this message? (1 = Yes, 0 = No): ");
        int delete_flag;
        scanf("%d", &delete_flag);
        if (delete_flag) {
            delete_message(sockfd, msg_num);
        }
        printf("Enter message number to fetch and delete (-1 to exit): ");
    }

    // Quit session
    quit_session(sockfd);
    close(sockfd);
    return 0;
}