//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <curl/curl.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char *username;
    char *password;
} credentials_t;

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    char *buffer = (char*)malloc(size * nmemb);
    if (buffer == NULL) {
        return 0;
    }
    memcpy(buffer, contents, size * nmemb);
    printf("%s", buffer);
    free(buffer);
    return nmemb;
}

int main(int argc, char **argv) {
    CURL *curl;
    CURLcode res;
    FILE *fp;
    char *recipient;
    char *subject;
    char *body;
    char *smtp_server;
    char *username;
    char *password;
    credentials_t credentials;

    if (argc!= 6) {
        printf("Usage: %s recipient subject body smtp_server username password\n", argv[0]);
        return 1;
    }

    recipient = argv[1];
    subject = argv[2];
    body = argv[3];
    smtp_server = argv[4];
    username = argv[5];
    password = argv[6];

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        credentials.username = username;
        credentials.password = password;

        curl_easy_setopt(curl, CURLOPT_URL, smtp_server);
        curl_easy_setopt(curl, CURLOPT_USERPWD, credentials);
        curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "AUTH LOGIN");
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);

        res = curl_easy_perform(curl);
        if (res!= CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        }

        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();

    fp = fopen("message.txt", "w");
    fprintf(fp, "To: %s\r\n", recipient);
    fprintf(fp, "Subject: %s\r\n", subject);
    fprintf(fp, "\r\n");
    fprintf(fp, "%s\r\n", body);
    fclose(fp);

    printf("Message saved to message.txt\n");

    return 0;
}