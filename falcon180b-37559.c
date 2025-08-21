//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: Dennis Ritchie
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>
#include<ctype.h>

#define MAX 1000
#define TRUE 1
#define FALSE 0

typedef struct {
    char date[10];
    char time[6];
    char title[100];
    char entry[MAX];
} Diary;

void addEntry(Diary *d, char *title, char *entry) {
    strcpy(d->title, title);
    strcpy(d->entry, entry);
}

void displayEntry(Diary *d) {
    printf("Date: %s\n", d->date);
    printf("Time: %s\n", d->time);
    printf("Title: %s\n", d->title);
    printf("Entry:\n%s\n", d->entry);
}

int main() {
    Diary d;
    FILE *fp;
    char ch;
    int count = 0;

    strcpy(d.date, "01/01/2022");
    strcpy(d.time, "12:00:00");

    fp = fopen("diary.txt", "r");

    if(fp == NULL) {
        printf("File does not exist.\n");
        exit(0);
    }

    while((ch = fgetc(fp))!= EOF) {
        if(count == 0) {
            if(ch == 'd') {
                fscanf(fp, "%s", d.date);
            }
            else if(ch == 't') {
                fscanf(fp, "%s", d.time);
            }
            else if(ch == 't') {
                fscanf(fp, "%s", d.title);
            }
            else if(ch == 'e') {
                fscanf(fp, "%s", d.entry);
                count = 1;
            }
        }
        else {
            strcat(d.entry, ch);
        }
    }

    fclose(fp);

    printf("Date: %s\n", d.date);
    printf("Time: %s\n", d.time);
    printf("Title: %s\n", d.title);
    printf("Entry:\n%s\n", d.entry);

    return 0;
}