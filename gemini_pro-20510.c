//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080

struct virus_signature {
    char *name;
    int size;
    unsigned char *data;
};

struct virus_scanner {
    int sockfd;
    pthread_t thread_id;
    struct virus_signature *signatures;
    int num_signatures;
};

struct scan_request {
    int sockfd;
    char *filename;
};

void *scanner_thread(void *arg) {
    struct virus_scanner *scanner = (struct virus_scanner *)arg;

    while (1) {
        // Wait for a scan request.
        struct scan_request request;
        int len = sizeof(request);
        if (recv(scanner->sockfd, &request, len, 0) != len) {
            perror("recv");
            continue;
        }

        // Open the file to be scanned.
        FILE *fp = fopen(request.filename, "rb");
        if (fp == NULL) {
            perror("fopen");
            continue;
        }

        // Read the file contents into memory.
        fseek(fp, 0, SEEK_END);
        long file_size = ftell(fp);
        fseek(fp, 0, SEEK_SET);
        char *file_contents = malloc(file_size);
        if (fread(file_contents, file_size, 1, fp) != 1) {
            perror("fread");
            fclose(fp);
            continue;
        }
        fclose(fp);

        // Scan the file for viruses.
        int found_virus = 0;
        for (int i = 0; i < scanner->num_signatures; i++) {
            struct virus_signature *signature = &scanner->signatures[i];
            if (memcmp(file_contents, signature->data, signature->size) == 0) {
                found_virus = 1;
                break;
            }
        }

        // Send the scan result back to the client.
        int result = found_virus;
        len = sizeof(result);
        if (send(request.sockfd, &result, len, 0) != len) {
            perror("send");
            continue;
        }

        // Free the memory used to store the file contents.
        free(file_contents);
    }

    return NULL;
}

int main() {
    // Initialize the virus scanner.
    struct virus_scanner scanner;
    scanner.sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (scanner.sockfd == -1) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);

    if (bind(scanner.sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) != 0) {
        perror("bind");
        return 1;
    }

    if (listen(scanner.sockfd, 5) != 0) {
        perror("listen");
        return 1;
    }

    // Load the virus signatures from a file.
    FILE *fp = fopen("signatures.txt", "r");
    if (fp == NULL) {
        perror("fopen");
        return 1;
    }

    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        char *name = strtok(line, ":");
        char *size_str = strtok(NULL, ":");
        char *data_str = strtok(NULL, "\n");

        int size = atoi(size_str);
        unsigned char *data = malloc(size);
        for (int i = 0; i < size; i++) {
            data[i] = (unsigned char)strtol(data_str + i * 2, NULL, 16);
        }

        struct virus_signature signature = {name, size, data};
        scanner.signatures = realloc(scanner.signatures, (scanner.num_signatures + 1) * sizeof(struct virus_signature));
        scanner.signatures[scanner.num_signatures++] = signature;
    }
    fclose(fp);

    // Create the scanner thread.
    if (pthread_create(&scanner.thread_id, NULL, scanner_thread, &scanner) != 0) {
        perror("pthread_create");
        return 1;
    }

    // Accept client connections and service scan requests.
    while (1) {
        struct sockaddr_in cliaddr;
        int len = sizeof(cliaddr);
        int client_sockfd = accept(scanner.sockfd, (struct sockaddr *)&cliaddr, &len);
        if (client_sockfd == -1) {
            perror("accept");
            continue;
        }

        // Receive the scan request from the client.
        struct scan_request request;
        len = sizeof(request);
        if (recv(client_sockfd, &request, len, 0) != len) {
            perror("recv");
            continue;
        }

        // Send the scan request to the scanner thread.
        if (send(scanner.sockfd, &request, len, 0) != len) {
            perror("send");
            continue;
        }

        // Close the client connection.
        close(client_sockfd);
    }

    // Cleanup.
    close(scanner.sockfd);
    pthread_join(scanner.thread_id, NULL);
    for (int i = 0; i < scanner.num_signatures; i++) {
        free(scanner.signatures[i].data);
    }
    free(scanner.signatures);

    return 0;
}