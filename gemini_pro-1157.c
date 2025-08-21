//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: asynchronous
#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#define BUF_SIZE 1024
#define MAX_CLIENTS 10

char* mime_types[] = {
    "text/html",
    "text/plain",
    "text/css",
    "image/jpeg",
    "image/png",
    "image/gif",
    "application/javascript",
    "application/json",
};

struct client_data {
    int sock;
    struct sockaddr_in addr;
    socklen_t addrlen;
    char buf[BUF_SIZE];
    int buflen;
    int state;
    char* filename;
    int filelen;
    char* filedata;
};

void handle_client(struct client_data* client) {
    switch (client->state) {
        case 0:
            if (client->buflen > 0) {
                char* method = strtok(client->buf, " ");
                char* path = strtok(NULL, " ");
                char* version = strtok(NULL, "\r\n");
                if (strcmp(method, "GET") == 0) {
                    if (path[0] == '/') {
                        path++;
                    }
                    struct stat st;
                    if (stat(path, &st) == 0) {
                        client->filename = path;
                        client->filelen = st.st_size;
                        client->state = 1;
                    } else {
                        client->state = 2;
                    }
                } else {
                    client->state = 2;
                }
            }
            break;
        case 1:
            if (client->filelen > 0) {
                client->filedata = malloc(client->filelen);
                int fd = open(client->filename, O_RDONLY);
                read(fd, client->filedata, client->filelen);
                close(fd);
                client->state = 3;
            }
            break;
        case 3:
            send(client->sock, "HTTP/1.1 200 OK\r\n", 17, 0);
            send(client->sock, "Content-Length: ", 16, 0);
            char buf[32];
            sprintf(buf, "%d\r\n", client->filelen);
            send(client->sock, buf, strlen(buf), 0);
            send(client->sock, "Content-Type: ", 14, 0);
            char* ext = strrchr(client->filename, '.');
            if (ext != NULL) {
                int extlen = strlen(ext);
                for (int i = 0; i < sizeof(mime_types) / sizeof(char*); i++) {
                    if (strcmp(ext + 1, mime_types[i]) == 0) {
                        send(client->sock, mime_types[i], strlen(mime_types[i]), 0);
                        break;
                    }
                }
            }
            send(client->sock, "\r\n", 2, 0);
            send(client->sock, client->filedata, client->filelen, 0);
            free(client->filedata);
            client->state = 4;
            break;
        case 4:
            close(client->sock);
            free(client);
            break;
    }
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Usage: %s <port>\n", argv[0]);
        return 1;
    }

    int port = atoi(argv[1]);

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        return 2;
    }

    int opt = 1;
    if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) != 0) {
        perror("setsockopt");
        return 3;
    }

    struct sockaddr_in addr = {
        .sin_family = AF_INET,
        .sin_port = htons(port),
        .sin_addr = {
            .s_addr = htonl(INADDR_ANY),
        },
    };

    if (bind(sock, (struct sockaddr*)&addr, sizeof(addr)) != 0) {
        perror("bind");
        return 4;
    }

    if (listen(sock, MAX_CLIENTS) != 0) {
        perror("listen");
        return 5;
    }

    while (1) {
        struct client_data* client = malloc(sizeof(struct client_data));
        client->sock = accept(sock, &client->addr, &client->addrlen);
        if (client->sock == -1) {
            perror("accept");
            free(client);
            continue;
        }
        handle_client(client);
    }

    close(sock);

    return 0;
}