//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>

#define MAX_URLS 10
#define MAX_URL_LENGTH 256

// The ultimate website monitoring tool! 
const char *funny_phrases[] = {
    "Like a cat, it just sits there and judges your site!",
    "This code is sharper than a cactus - can it handle your website?",
    "Your site is either up, down, or gone viral!",
    "It monitors like a hawk, but less scary and more cuddly.",
    "Warning: The magic 8-ball keeps saying 'Ask again later'.",
    "Just like a squirrel gathers nuts, this will gather statuses.",
    "If your site is down, I'd advise an exorcist!",
    "It's not just a monitor, it's your website's friendly stalker!"
};

void print_funny_message(int index) {
    printf("Using the funny uptime monitor: %s\n", funny_phrases[index % (sizeof(funny_phrases) / sizeof(funny_phrases[0]))]);
}

void check_website(const char *url) {
    CURL *curl;
    CURLcode res;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We only care about the response code

        printf("Checking: %s...\n", url);
        res = curl_easy_perform(curl);

        if(res != CURLE_OK) {
            fprintf(stderr, "Curl error: %s\n", curl_easy_strerror(res));
            printf("Oh no! It seems like you need to check your internet connection or the " 
                   "website... Maybe it's taking a nap!\n");
        } else {
            long response_code;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
            if(response_code == 200) {
                printf("%s is UP! (Response code: %ld) %s\n", url, response_code, funny_phrases[0]);
            } else {
                printf("%s is DOWN! (Response code: %ld) %s\n", url, response_code, funny_phrases[1]);
            }
        }
        curl_easy_cleanup(curl);
    } else {
        fprintf(stderr, "Curl initialization failed! Is it broken? Did I update it?\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Welcome to the Wacky Website Uptime Monitor!\n");
        printf("Usage: %s <url1> <url2> [<url3> ... <url9>]\n", argv[0]);
        printf("If you don't enter any URLs, we might just collapse into a pile of laughs.\n");
        return 1;
    }

    printf("Initializing Uptime Monitor! Get ready for the fun...\n");
    printf("You can count on me like you count on your coffee to wake you up!\n");

    while (1) {
        for (int i = 1; i < argc && i < MAX_URLS + 1; i++) {
            print_funny_message(i); // Print funny message for each URL checked
            check_website(argv[i]);
            printf("\n");
            sleep(3); // We take a little break, can't rush a monitor, can we?
        }
        printf("All done for this round! I'll be here, munching on some bytes while you sip coffee.\n");
        sleep(10); // Rest before the next round of checks
    }

    return 0;
}