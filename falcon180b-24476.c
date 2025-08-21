//Falcon-180B DATASET v1.0 Category: Building a IMAP Client ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <curl/curl.h>

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    FILE *file = (FILE *)userp;
    return fwrite(contents, size, nmemb, file);
}

int main(int argc, char *argv[])
{
    CURL *curl;
    FILE *fp;
    CURLcode res;

    if(argc!= 5)
    {
        fprintf(stderr, "Usage: %s <imap_server> <username> <password> <output_file>\n", argv[0]);
        return 1;
    }

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl)
    {
        char url[256];
        sprintf(url, "imap://%s:%s@%s", argv[1], argv[2], argv[1]);

        fp = fopen(argv[4], "w");
        if(!fp)
        {
            fprintf(stderr, "Failed to open output file.\n");
            return 2;
        }

        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);

        curl_easy_setopt(curl, CURLOPT_USERPWD, argv[2]);
        curl_easy_setopt(curl, CURLOPT_USE_SSL, CURLUSESSL_ALL);

        res = curl_easy_perform(curl);
        if(res!= CURLE_OK)
        {
            fprintf(stderr, "IMAP fetch failed: %s\n", curl_easy_strerror(res));
            fclose(fp);
            remove(argv[4]);
            return 3;
        }

        fclose(fp);
    }
    else
    {
        fprintf(stderr, "Failed to initialize curl.\n");
        return 4;
    }

    curl_global_cleanup();
    return 0;
}