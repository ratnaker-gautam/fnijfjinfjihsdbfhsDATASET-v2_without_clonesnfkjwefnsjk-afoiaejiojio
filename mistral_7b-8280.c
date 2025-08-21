//MISTRAL-7B DATASET v1.0 Category: Building a HTTP Client ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <time.h>
#include <curl/curl.h>

size_t write_data(void *ptr, size_t size, size_t nmemb, FILE *stream) {
    size_t written = fwrite(ptr, size, nmemb, stream);
    return written;
}

int main() {
    CURL *curl;
    CURLcode res;
    char *url;
    FILE *fp;
    char filename[100];

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        url = malloc(sizeof(char) * 100);
        sprintf(url, "https://api.weatherapi.com/v1/rand.json?apikey=YOUR_API_KEY");

        fp = fopen("image.jpg", "wb");

        res = curl_easy_setopt(curl, CURLOPT_URL, url);
        res = curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
        res = curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);

        struct curl_slist *headers = NULL;
        headers = curl_slist_append(headers, "User-Agent: Mozilla/5.0 (X11; Linux x86_64; rv:10.0) Gecko/20100101 Firefox/10.0");
        res = curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

        res = curl_easy_perform(curl);

        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        } else {
            printf("Image downloaded successfully.\n");

            // Get a random number to generate a filename
            int random = rand() % 1000;
            sprintf(filename, "image_%d.jpg", random);

            // Rename the file
            rename("image.jpg", filename);

            printf("File saved as %s.\n", filename);
        }

        // Free resources
        curl_easy_cleanup(curl);
        curl_slist_free_all(headers);
        free(url);
        fclose(fp);
    }

    curl_global_cleanup();

    return 0;
}