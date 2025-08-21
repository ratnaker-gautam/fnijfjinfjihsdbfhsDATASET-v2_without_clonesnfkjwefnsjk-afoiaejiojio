//LLAMA2-13B DATASET v1.0 Category: Image Editor ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/select.h>
#include <unistd.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sock, conn_sock;
    struct sockaddr_in server, client;
    socklen_t clen = sizeof(client);
    char buffer[2048];
    char img_data[1024];
    int img_width, img_height;

    // Create server socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(1);
    }

    // Set up server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind server socket to address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept incoming connection
        if ((conn_sock = accept(sock, (struct sockaddr *)&client, &clen)) < 0) {
            perror("accept failed");
            exit(1);
        }

        // Receive image data from client
        read(conn_sock, buffer, 2048);
        img_data[0] = '\0';
        strcat(img_data, buffer);

        // Extract image dimensions from data
        sscanf(img_data, "%d%d", &img_width, &img_height);

        // Create new image buffer
        char *img_buf = (char *)malloc(img_width * img_height * 3 * sizeof(char));
        for (int i = 0; i < img_width * img_height; i++) {
            img_buf[i * 3] = buffer[i * 3];
            img_buf[i * 3 + 1] = buffer[i * 3 + 1];
            img_buf[i * 3 + 2] = buffer[i * 3 + 2];
        }

        // Draw image on screen
        printf("Drawing image...\n");
        for (int i = 0; i < img_width; i++) {
            for (int j = 0; j < img_height; j++) {
                printf("%c", img_buf[i * img_height * 3 + j * 3]);
            }
            printf("\n");
        }

        // Send image data back to client
        send(conn_sock, img_buf, img_width * img_height * 3, 0);

        // Free image buffer
        free(img_buf);

        // Close connection
        close(conn_sock);
    }

    return 0;
}