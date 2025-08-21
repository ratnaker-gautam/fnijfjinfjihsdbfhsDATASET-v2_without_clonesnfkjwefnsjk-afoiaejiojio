//Falcon-180B DATASET v1.0 Category: Building a IMAP Client ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <curl/curl.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#define BUFFER_SIZE 1024
#define USERNAME "your_username"
#define PASSWORD "your_password"
#define SERVER "imap.gmail.com"
#define PORT 993

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp)
{
    FILE* file = (FILE*)userp;
    return fwrite(contents, size, nmemb, file);
}

int progress_callback(void* clientp, curl_off_t dltotal, curl_off_t dlnow, curl_off_t ultotal, curl_off_t ulnow)
{
    FILE* file = (FILE*)clientp;
    int progress = (int)((dlnow * 100) / dltotal);
    fprintf(file, "Download progress: %d%%\r", progress);
    fflush(file);
    return 0;
}

int main()
{
    CURL* curl;
    FILE* file;
    char readBuffer[BUFFER_SIZE];
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if (curl) {
        file = fopen("output.txt", "wb");
        if (file) {
            curl_easy_setopt(curl, CURLOPT_URL, "imap://" USERNAME ":" PASSWORD "@" SERVER "/");
            curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
            curl_easy_setopt(curl, CURLOPT_WRITEDATA, file);
            curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L);
            curl_easy_setopt(curl, CURLOPT_PROGRESSFUNCTION, progress_callback);
            curl_easy_setopt(curl, CURLOPT_PROGRESSDATA, file);
            curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 1L);
            curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 2L);
            curl_easy_perform(curl);
            curl_easy_cleanup(curl);
            fclose(file);
        }
    }
    curl_global_cleanup();
    return 0;
}