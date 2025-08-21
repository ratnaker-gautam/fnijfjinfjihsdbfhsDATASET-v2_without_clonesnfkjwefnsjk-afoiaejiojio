//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BUFFER_SIZE 102400 // 100 KB buffer size
#define PORT 21 // FTP port

void ftp_connect(const char* host, const char* user, const char* pass);
size_t write_data(void* buffer, size_t size, size_t nmemb, FILE* stream);

int main(int argc, char** argv) {
    if (argc!= 4) {
        printf("Usage: %s <host> <username> <password>\n", argv[0]);
        return 1;
    }

    const char* host = argv[1];
    const char* user = argv[2];
    const char* pass = argv[3];

    ftp_connect(host, user, pass);
    
    return 0;
}

void ftp_connect(const char* host, const char* user, const char* pass) {
    CURL* curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        struct curl_slist* headers = NULL;
        headers = curl_slist_append(headers, "USER ");
        headers = curl_slist_append(headers, user);
        headers = curl_slist_append(headers, "\r\n");
        headers = curl_slist_append(headers, "PASS ");
        headers = curl_slist_append(headers, pass);
        headers = curl_slist_append(headers, "\r\n");

        curl_easy_setopt(curl, CURLOPT_URL, host);
        curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "AUTH TLS");
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, stdout);

        res = curl_easy_perform(curl);
        if (res!= CURLE_OK) {
            fprintf(stderr, "FTP Connect failed: %s\n",
                    curl_easy_strerror(res));
        }

        curl_easy_cleanup(curl);
        curl_global_cleanup();
    }
}

size_t write_data(void* buffer, size_t size, size_t nmemb, FILE* stream) {
    size_t written = 0;
    while (written < size * nmemb) {
        ssize_t ret = fwrite(buffer + written, 1, size * nmemb - written, stream);
        if (ret == 0) {
            break;
        }
        written += ret;
    }
    return written;
}