//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define BUFFER_SIZE 1024
#define THREAD_COUNT 10

struct hostent *host;
int port;
char *server_name;

void *download_thread(void *arg) {
    char *url = (char *) arg;
    FILE *fp;
    char filename[100];
    time_t start, end;
    double elapsed_time;
    int bytes_read;
    char buffer[BUFFER_SIZE];

    strcpy(filename, "output.txt");
    fp = fopen(filename, "wb");

    time(&start);
    bytes_read = 0;
    while ((bytes_read = fread(buffer, 1, BUFFER_SIZE, fp)) > 0) {
        if (fwrite(buffer, 1, bytes_read, fp)!= bytes_read) {
            printf("Error writing to file\n");
            exit(1);
        }
        bytes_read = 0;
    }
    fclose(fp);

    time(&end);
    elapsed_time = difftime(end, start);
    printf("Downloaded %s in %.2f seconds\n", url, elapsed_time);

    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <server_name> <url>\n", argv[0]);
        exit(1);
    }

    server_name = argv[1];
    port = 80;

    if ((host = gethostbyname(server_name)) == NULL) {
        printf("Error: Invalid server name\n");
        exit(1);
    }

    pthread_t threads[THREAD_COUNT];
    int i;

    for (i = 0; i < THREAD_COUNT; i++) {
        pthread_create(&threads[i], NULL, download_thread, argv[2]);
    }

    for (i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}