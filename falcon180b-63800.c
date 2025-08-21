//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <math.h>

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t realsize = size * nmemb;
    char *ptr = (char*)userp;
    memcpy(ptr, contents, realsize);
    return realsize;
}

int main() {
    CURL *curl;
    CURLcode res;
    char *url = "https://www.speedtest.net/speedtest.php?test=1";
    char *data = NULL;
    size_t len = 0;
    FILE *fp = NULL;
    char filename[50] = "speedtest.html";
    double download_speed = 0;
    double upload_speed = 0;
    double ping = 0;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &data);
        res = curl_easy_perform(curl);

        if(res!= CURLE_OK)
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));

        curl_easy_cleanup(curl);
    }

    if(data) {
        fp = fopen(filename, "w");
        if(fp) {
            fwrite(data, 1, len, fp);
            fclose(fp);
        }
        else
            fprintf(stderr, "Unable to open file %s\n", filename);
    }

    if(data) {
        free(data);
        data = NULL;
    }

    if(fp) {
        fp = fopen(filename, "r");
        if(fp) {
            while((fscanf(fp, "Download Speed: %lf", &download_speed)) == 1)
                ;
            while((fscanf(fp, "Upload Speed: %lf", &upload_speed)) == 1)
                ;
            while((fscanf(fp, "Ping: %lf", &ping)) == 1)
                ;
            fclose(fp);
            remove(filename);
        }
        else
            fprintf(stderr, "Unable to open file %s\n", filename);
    }

    printf("Download Speed: %.2lf Mbps\n", download_speed);
    printf("Upload Speed: %.2lf Mbps\n", upload_speed);
    printf("Ping: %.2lf ms\n", ping);

    curl_global_cleanup();
    return 0;
}