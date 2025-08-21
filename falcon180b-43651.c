//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LEN 1024
#define MAX_HTML_LEN 2048

typedef struct {
    char url[MAX_URL_LEN];
    char html[MAX_HTML_LEN];
} Page;

typedef struct {
    Page *pages;
    int num_pages;
    int max_pages;
} Browser;

void init_browser(Browser *browser) {
    browser->pages = malloc(sizeof(Page));
    browser->num_pages = 1;
    browser->max_pages = 1;
}

void add_page(Browser *browser, char *url, char *html) {
    if (browser->num_pages >= browser->max_pages) {
        browser->max_pages *= 2;
        browser->pages = realloc(browser->pages, sizeof(Page) * browser->max_pages);
    }
    strcpy(browser->pages[browser->num_pages - 1].url, url);
    strcpy(browser->pages[browser->num_pages - 1].html, html);
    browser->num_pages++;
}

void print_page(Page page) {
    printf("URL: %s\n", page.url);
    printf("HTML:\n%s", page.html);
}

void print_browser(Browser browser) {
    for (int i = 0; i < browser.num_pages; i++) {
        print_page(browser.pages[i]);
    }
}

int main() {
    Browser browser;
    init_browser(&browser);

    add_page(&browser, "https://www.google.com", "<html><body><h1>Google</h1></body></html>");
    add_page(&browser, "https://www.yahoo.com", "<html><body><h1>Yahoo</h1></body></html>");
    add_page(&browser, "https://www.bing.com", "<html><body><h1>Bing</h1></body></html>");

    print_browser(browser);

    return 0;
}