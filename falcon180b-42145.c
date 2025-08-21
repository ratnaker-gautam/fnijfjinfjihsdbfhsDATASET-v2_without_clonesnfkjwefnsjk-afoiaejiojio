//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define BUF_SIZE 1024

void read_callback(char *ptr, size_t size, size_t nmemb, void *userp) {
    FILE *file = (FILE *)userp;
    fwrite(ptr, size, nmemb, file);
    return 0;
}

void write_callback(char *ptr, size_t size, size_t nmemb, void *userp) {
    FILE *file = (FILE *)userp;
    fwrite(ptr, size, nmemb, file);
    return 0;
}

int main(int argc, char *argv[]) {
    CURL *curl;
    FILE *file;
    CURLcode res;
    char read_buf[BUF_SIZE];
    char write_buf[BUF_SIZE];

    if (argc!= 4) {
        printf("Usage: %s <ftp_server> <username> <password>\n", argv[0]);
        return 1;
    }

    curl_global_init(CURL_GLOBAL_DEFAULT);

    curl = curl_easy_init();
    if (curl) {
        strcpy(write_buf, "USER ");
        strcat(write_buf, argv[2]);
        write_buf[strlen(write_buf)] = '\r';
        write_buf[strlen(write_buf)] = '\n';

        strcpy(write_buf, "PASS ");
        strcat(write_buf, argv[3]);
        write_buf[strlen(write_buf)] = '\r';
        write_buf[strlen(write_buf)] = '\n';

        curl_easy_setopt(curl, CURLOPT_URL, argv[1]);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, stdout);
        curl_easy_setopt(curl, CURLOPT_READFUNCTION, read_callback);
        curl_easy_setopt(curl, CURLOPT_READDATA, &file);
        curl_easy_setopt(curl, CURLOPT_INFILESIZE, 0);

        res = curl_easy_perform(curl);
        if (res!= CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        }

        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();

    return 0;
}