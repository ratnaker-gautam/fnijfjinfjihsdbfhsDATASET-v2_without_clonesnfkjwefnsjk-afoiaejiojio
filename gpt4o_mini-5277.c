//GPT-4o-mini DATASET v1.0 Category: Building a FTP Client ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <dirent.h>

#define BUFFER_SIZE 1024
#define FTP_PORT 21
#define MAX_CONNECTIONS 5

typedef struct {
    char *hostname;
    char *username;
    char *password;
    char *command;
} FTPClientParams;

void *ftp_client(void *params) {
    FTPClientParams *ftpParams = (FTPClientParams *)params;
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Error creating socket");
        pthread_exit(NULL);
    }

    // Set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(FTP_PORT);
    inet_pton(AF_INET, ftpParams->hostname, &server_addr.sin_addr);

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        close(sock);
        pthread_exit(NULL);
    }

    recv(sock, buffer, sizeof(buffer), 0);
    printf("Server: %s\n", buffer);

    // Login
    sprintf(buffer, "USER %s\r\n", ftpParams->username);
    send(sock, buffer, strlen(buffer), 0);
    recv(sock, buffer, sizeof(buffer), 0);
    printf("Server: %s\n", buffer);

    sprintf(buffer, "PASS %s\r\n", ftpParams->password);
    send(sock, buffer, strlen(buffer), 0);
    recv(sock, buffer, sizeof(buffer), 0);
    printf("Server: %s\n", buffer);

    // Send command
    sprintf(buffer, "%s\r\n", ftpParams->command);
    send(sock, buffer, strlen(buffer), 0);
    recv(sock, buffer, sizeof(buffer), 0);
    printf("Server: %s\n", buffer);

    // Close connection
    sprintf(buffer, "QUIT\r\n");
    send(sock, buffer, strlen(buffer), 0);
    close(sock);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[MAX_CONNECTIONS];
    FTPClientParams ftpParams[MAX_CONNECTIONS];

    // Sample FTP client data
    char *hosts[] = {
        "192.168.1.1",
        "192.168.1.2",
        "192.168.1.3",
        "192.168.1.4",
        "192.168.1.5"
    };

    char *usernames[] = {
        "user1",
        "user2",
        "user3",
        "user4",
        "user5"
    };

    char *passwords[] = {
        "pass1",
        "pass2",
        "pass3",
        "pass4",
        "pass5"
    };

    char *commands[] = {
        "LIST",
        "NLST",
        "PWD",
        "CWD /",
        "QUIT"
    };

    // Create threads for FTP connections
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        ftpParams[i].hostname = hosts[i];
        ftpParams[i].username = usernames[i];
        ftpParams[i].password = passwords[i];
        ftpParams[i].command = commands[i];

        if (pthread_create(&threads[i], NULL, ftp_client, (void *)&ftpParams[i]) != 0) {
            perror("Failed to create thread");
        }
    }

    // Wait for threads to finish
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All FTP operations completed.\n");
    return 0;
}