//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <curl/curl.h>

#define BUFFER_SIZE 1024
#define MAX_DOWNLOAD_SPEED 1000000
#define MAX_UPLOAD_SPEED 1000000

struct SpeedTest {
    double download_speed;
    double upload_speed;
};

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    ((char*)userp)[size*nmemb] = '\0';
    return size * nmemb;
}

double CalculateSpeed(struct SpeedTest* speed_test, char* buffer, size_t buffer_size) {
    double speed = 0.0;
    char* token = strtok(buffer, " \n");
    while (token!= NULL) {
        if (strcmp(token, "Download Speed") == 0) {
            token = strtok(NULL, " \n");
            speed = atof(token);
            speed_test->download_speed = speed;
        } else if (strcmp(token, "Upload Speed") == 0) {
            token = strtok(NULL, " \n");
            speed = atof(token);
            speed_test->upload_speed = speed;
        }
        token = strtok(NULL, " \n");
    }
    return speed;
}

int main() {
    CURL* curl;
    FILE* fp;
    char* url = "https://speedtest.net/speedtest.php";
    char* user_agent = "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/58.0.3029.110 Safari/537.3";
    char* buffer;
    struct SpeedTest speed_test;
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_USERAGENT, user_agent);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &buffer);
        curl_easy_perform(curl);
        curl_easy_cleanup(curl);
        fp = fopen("speedtest.log", "w");
        fprintf(fp, "Download Speed: %lf\n", speed_test.download_speed);
        fprintf(fp, "Upload Speed: %lf\n", speed_test.upload_speed);
        fclose(fp);
    }
    curl_global_cleanup();
    return 0;
}