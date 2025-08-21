//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

struct website_info {
    char *url;
    char *last_response;
    time_t last_checked;
};

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    ((char *)userp)[size * nmemb - 1] = '\0';
    return size * nmemb;
}

int main(int argc, char *argv[])
{
    CURL *curl;
    FILE *fp;
    struct website_info websites[10];
    int num_websites = 0;
    char line[1024];
    char *token;

    // Initialize cURL
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        // Open file containing list of websites
        fp = fopen("websites.txt", "r");

        if(fp) {
            while(fgets(line, sizeof(line), fp)) {
                token = strtok(line, "\n");
                if(token) {
                    websites[num_websites].url = strdup(token);
                    websites[num_websites].last_response = NULL;
                    websites[num_websites].last_checked = time(NULL);
                    num_websites++;
                }
            }

            fclose(fp);

            // Check each website every 5 minutes
            while(1) {
                for(int i = 0; i < num_websites; i++) {
                    if(difftime(time(NULL), websites[i].last_checked) >= 300) {
                        websites[i].last_response = malloc(1024);

                        curl_easy_setopt(curl, CURLOPT_URL, websites[i].url);
                        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
                        curl_easy_setopt(curl, CURLOPT_WRITEDATA, websites[i].last_response);

                        curl_easy_perform(curl);

                        printf("Website %s is %s\n", websites[i].url, websites[i].last_response);

                        websites[i].last_checked = time(NULL);
                    }
                }

                sleep(300);
            }
        } else {
            printf("Unable to open file\n");
        }

        curl_easy_cleanup(curl);
        curl_global_cleanup();
    }

    return 0;
}