//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_URL_LENGTH 1024
#define SPEED_TEST_SERVER "speedtest.net"

typedef struct {
    char *url;
    double speed;
} SpeedTestResult;

static size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    ((char *)userp)[((size_t)0)*nmemb] = '\0';
    return size * nmemb;
}

static int ProgressCallback(void *clientp, curl_off_t dltotal, curl_off_t dlnow, curl_off_t ultotal, curl_off_t ulnow) {
    double progress = (double)dlnow / (double)dltotal * 100.0;
    printf("%.2f%%\r", progress);
    fflush(stdout);
    return 0;
}

static void ChildProcess(const char *url) {
    CURL *curl;
    CURLcode res;
    FILE *fp;
    char readBuffer[4096];

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        fp = fopen(url, "wb");
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);
        curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L);
        curl_easy_setopt(curl, CURLOPT_PROGRESSFUNCTION, ProgressCallback);
        res = curl_easy_perform(curl);

        if(res!= CURLE_OK)
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));

        curl_easy_cleanup(curl);
        fclose(fp);
    }

    curl_global_cleanup();
    exit(0);
}

static void ParentProcess(SpeedTestResult *result) {
    pid_t childPid;
    int status;

    childPid = fork();

    if (childPid == -1) {
        perror("fork");
        exit(1);
    } else if (childPid == 0) {
        char url[MAX_URL_LENGTH];
        sprintf(url, "https://%s/speedtest/download?file=%d", SPEED_TEST_SERVER, rand());
        ChildProcess(url);
    } else {
        waitpid(childPid, &status, 0);
        result->speed = (double)status / 1024.0;
    }
}

int main() {
    SpeedTestResult result;

    ParentProcess(&result);

    printf("Download speed: %.2f KB/s\n", result.speed);

    return 0;
}