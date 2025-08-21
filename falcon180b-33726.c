//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define FTP_SERVER "ftp.example.com"
#define FTP_USER "username"
#define FTP_PASS "password"

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    FILE *file = (FILE *)userp;
    return fwrite(contents, size, nmemb, file);
}

int main(int argc, char *argv[])
{
    CURL *curl;
    FILE *file;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        file = fopen("output.txt", "wb");
        if(file == NULL) {
            printf("Error opening file for writing.\n");
            exit(1);
        }

        curl_easy_setopt(curl, CURLOPT_URL, "ftp://" FTP_USER ":" FTP_PASS "@" FTP_SERVER "/file.txt");
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, file);

        res = curl_easy_perform(curl);

        if(res!= CURLE_OK) {
            printf("Error downloading file: %s\n", curl_easy_strerror(res));
            fclose(file);
            exit(1);
        }

        fclose(file);
        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();
    return 0;
}