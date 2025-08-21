//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SERVER_PORT 993         // IMAP over SSL/TLS
#define BUFFER_SIZE 1024
#define USERNAME "your_email@example.com"
#define PASSWORD "your_password"
#define IMAP_SERVER "imap.example.com"

void die(const char *message) {
    perror(message);
    exit(1);
}

void imap_send(int sockfd, const char *cmd) {
    write(sockfd, cmd, strlen(cmd));
}

void imap_receive(int sockfd) {
    char buffer[BUFFER_SIZE];
    int read_bytes;

    while ((read_bytes = read(sockfd, buffer, BUFFER_SIZE - 1)) > 0) {
        buffer[read_bytes] = '\0';
        printf("%s", buffer);
    }
}

void imap_login(int sockfd) {
    char cmd[BUFFER_SIZE];

    sprintf(cmd, "a001 LOGIN %s %s\r\n", USERNAME, PASSWORD);
    imap_send(sockfd, cmd);
    imap_receive(sockfd);
}

void imap_select_folder(int sockfd, const char *folder) {
    char cmd[BUFFER_SIZE];

    sprintf(cmd, "a002 SELECT \"%s\"\r\n", folder);
    imap_send(sockfd, cmd);
    imap_receive(sockfd);
}

void imap_fetch_email(int sockfd, const char *email_id) {
    char cmd[BUFFER_SIZE];

    sprintf(cmd, "a003 FETCH %s BODY[]\r\n", email_id);
    imap_send(sockfd, cmd);
    imap_receive(sockfd);
}

void imap_list_folders(int sockfd) {
    const char *cmd = "a004 LIST \"\" \"*\"\r\n";
    imap_send(sockfd, cmd);
    imap_receive(sockfd);
}

void imap_logout(int sockfd) {
    const char *cmd = "a005 LOGOUT\r\n";
    imap_send(sockfd, cmd);
    imap_receive(sockfd);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        die("Socket creation failed");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, IMAP_SERVER, &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        die("Connection to IMAP server failed");
    }

    imap_login(sockfd);
    imap_list_folders(sockfd);
    imap_select_folder(sockfd, "INBOX");
    imap_fetch_email(sockfd, "1");   // Fetch the first email
    imap_logout(sockfd);

    close(sockfd);
    return 0;
}