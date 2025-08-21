//Falcon2-11B DATASET v1.0 Category: Building a FTP Client ; Style: medieval
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

int main() {
    int socket_desc, port_no, n;
    struct sockaddr_in server_addr;
    char buffer[1024], command[128], reply[1024], file_name[64], host_name[64];
    FILE *fp;

    socket_desc = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_desc < 0) {
        perror("Error creating socket");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(21);
    server_addr.sin_addr.s_addr = inet_addr("192.168.1.1");

    if (connect(socket_desc, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error connecting to server");
        return 1;
    }

    while (1) {
        printf("FTP> ");
        fgets(buffer, sizeof(buffer), stdin);

        if (strlen(buffer) == 0)
            continue;

        if (strcmp(buffer, "QUIT") == 0)
            break;

        if (strncmp(buffer, "USER ", 5) == 0) {
            strcpy(host_name, "username");
            printf("331 User name okay, need password.\n");
        } else if (strncmp(buffer, "PASS ", 5) == 0) {
            strcpy(host_name, "password");
            printf("230 Login successful.\n");
        } else if (strncmp(buffer, "PWD", 3) == 0) {
            n = send(socket_desc, host_name, strlen(host_name), 0);
            if (n < 0) {
                perror("Error sending data");
                return 1;
            }

            n = recv(socket_desc, buffer, sizeof(buffer), 0);
            if (n < 0) {
                perror("Error receiving data");
                return 1;
            }

            printf("257 \"%s\"\n", buffer);
        } else if (strncmp(buffer, "CDUP", 4) == 0) {
            n = send(socket_desc, host_name, strlen(host_name), 0);
            if (n < 0) {
                perror("Error sending data");
                return 1;
            }

            n = recv(socket_desc, buffer, sizeof(buffer), 0);
            if (n < 0) {
                perror("Error receiving data");
                return 1;
            }

            printf("200 Directory changed successfully.\n");
        } else if (strncmp(buffer, "CWD ", 4) == 0) {
            strcpy(file_name, buffer + 4);
            printf("250 Directory changed to \"%s\"\n", file_name);
        } else if (strncmp(buffer, "TYPE ", 5) == 0) {
            printf("200 Type set to \"%s\"\n", buffer + 5);
        } else if (strncmp(buffer, "MKD ", 4) == 0) {
            strcpy(file_name, buffer + 4);
            printf("257 \"%s\" created.\n", file_name);
        } else if (strncmp(buffer, "STOR ", 5) == 0) {
            printf("150 Opening data connection.\n");
            fp = fdopen(fileno(socket_desc), "w");
            if (fp == NULL) {
                perror("Error opening file");
                return 1;
            }

            while (fgets(buffer, sizeof(buffer), stdin)!= NULL)
                fputs(buffer, fp);

            fclose(fp);

            printf("226 File transfer complete.\n");
        } else if (strncmp(buffer, "LIST", 5) == 0) {
            n = send(socket_desc, host_name, strlen(host_name), 0);
            if (n < 0) {
                perror("Error sending data");
                return 1;
            }

            n = recv(socket_desc, reply, sizeof(reply), 0);
            if (n < 0) {
                perror("Error receiving data");
                return 1;
            }

            printf("200 %s\n", reply);
        } else if (strncmp(buffer, "RETR ", 5) == 0) {
            n = send(socket_desc, host_name, strlen(host_name), 0);
            if (n < 0) {
                perror("Error sending data");
                return 1;
            }

            n = recv(socket_desc, buffer, sizeof(buffer), 0);
            if (n < 0) {
                perror("Error receiving data");
                return 1;
            }

            printf("150 Opening data connection.\n");
            fp = fdopen(fileno(socket_desc), "w");
            if (fp == NULL) {
                perror("Error opening file");
                return 1;
            }

            while (fgets(buffer, sizeof(buffer), stdin)!= NULL)
                fputs(buffer, fp);

            fclose(fp);

            printf("226 File transfer complete.\n");
        } else if (strncmp(buffer, "QUIT", 4) == 0) {
            printf("221 Goodbye.\n");
            break;
        } else {
            printf("500 Syntax error.\n");
        }
    }

    close(socket_desc);

    return 0;
}