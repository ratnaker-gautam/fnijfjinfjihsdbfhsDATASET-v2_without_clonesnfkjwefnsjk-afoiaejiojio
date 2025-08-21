//Falcon-180B DATASET v1.0 Category: Building a IMAP Client ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#include <curl/curl.h>

static size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    size_t realsize = size * nmemb;
    FILE *file = (FILE *)userp;
    return fwrite(contents, realsize, 1, file);
}

int main()
{
    CURL *curl;
    FILE *file;
    char url[256];
    char username[64];
    char password[64];
    char folder[256];
    char search[256];
    char response[1024];
    int port = 993;
    int ret;

    printf("Enter IMAP server URL: ");
    fgets(url, 256, stdin);
    url[strcspn(url, "\r\n")] = '\0';

    printf("Enter username: ");
    fgets(username, 64, stdin);
    username[strcspn(username, "\r\n")] = '\0';

    printf("Enter password: ");
    fgets(password, 64, stdin);
    password[strcspn(password, "\r\n")] = '\0';

    printf("Enter folder to search: ");
    fgets(folder, 256, stdin);
    folder[strcspn(folder, "\r\n")] = '\0';

    printf("Enter search query: ");
    fgets(search, 256, stdin);
    search[strcspn(search, "\r\n")] = '\0';

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        snprintf(url, 256, "imap://%s:%d", url, port);
        snprintf(folder, 256, "%s/%s", url, folder);

        curl_easy_setopt(curl, CURLOPT_URL, folder);
        curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "SEARCH");
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, search);

        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        file = fopen("output.txt", "wb");
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, file);

        ret = curl_easy_perform(curl);
        if (ret!= CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(ret));
        } else {
            printf("Search completed successfully.\n");
        }

        fclose(file);
        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();
    return 0;
}