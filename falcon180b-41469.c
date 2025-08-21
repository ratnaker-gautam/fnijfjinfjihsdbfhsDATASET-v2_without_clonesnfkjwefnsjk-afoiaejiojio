//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100

typedef struct {
    char title[100];
    char content[500];
    int date;
} entry;

entry diary[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* title, char* content) {
    strcpy(diary[num_entries].title, title);
    strcpy(diary[num_entries].content, content);
    diary[num_entries].date = time(NULL);
    num_entries++;
}

void view_entries() {
    for (int i = 0; i < num_entries; i++) {
        printf("Title: %s\n", diary[i].title);
        printf("Content:\n%s\n", diary[i].content);
        printf("Date: %d\n\n", diary[i].date);
    }
}

void search_entries(char* keyword) {
    for (int i = 0; i < num_entries; i++) {
        if (strstr(diary[i].content, keyword)) {
            printf("Title: %s\n", diary[i].title);
            printf("Content:\n%s\n", diary[i].content);
            printf("Date: %d\n\n", diary[i].date);
        }
    }
}

int main() {
    add_entry("My First Entry", "Hello world!");
    add_entry("My Second Entry", "Today was a good day.");
    add_entry("My Third Entry", "I had pizza for dinner.");
    
    view_entries();
    
    char keyword[100];
    printf("Enter a keyword to search for: ");
    scanf("%s", keyword);
    search_entries(keyword);
    
    return 0;
}