//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} Entry;

Entry entries[MAX_ENTRIES];
int numEntries = 0;

void addEntry(char* date, char* entry) {
    if (numEntries >= MAX_ENTRIES) {
        printf("Error: maximum number of entries reached.\n");
        return;
    }

    strcpy(entries[numEntries].date, date);
    strcpy(entries[numEntries].entry, entry);

    numEntries++;
}

void viewEntries() {
    printf("Diary Entries:\n");

    for (int i = 0; i < numEntries; i++) {
        printf("%s - %s\n", entries[i].date, entries[i].entry);
    }
}

int main() {
    srand(time(NULL));

    char* dates[] = {"January 1, 2022", "February 14, 2022", "March 17, 2022", "April 20, 2022", "May 25, 2022", "June 30, 2022", "July 4, 2022", "August 15, 2022", "September 21, 2022", "October 31, 2022", "November 11, 2022", "December 25, 2022"};
    char* entries[] = {"Today was a great day! I went to the park and had a picnic with my friends. The weather was perfect and the food was delicious.", "I had a terrible day today. I woke up late, spilled coffee on my shirt, and missed my train. I hope tomorrow is better.", "I finally finished my book! It was such a good story, I couldn't put it down. I'm excited to start a new one.", "I went to a concert tonight and it was amazing! The music was so loud and the crowd was so energetic. I had a blast!", "I had a job interview today and I think it went well. I'm really hoping to get the position.", "I had a lazy day today and just watched movies all day. Sometimes it's nice to just relax and do nothing.", "I went on a hike today and the views were breathtaking. I love being in nature and getting some exercise.", "I celebrated my birthday today with my family and friends. It was a great day filled with love and laughter.", "I had a doctor's appointment today and got some good news. I'm feeling relieved and grateful.", "I went to a wedding today and it was so beautiful. I love seeing people in love and celebrating their special day.", "I had a scary experience today and I'm just glad it's over. I'm feeling a bit shaken up but I'll be okay.", "I had a productive day today and got a lot of work done. It feels good to be on top of things.", "I went to a party tonight and had a lot of fun. I met some new people and had some great conversations."};

    for (int i = 0; i < sizeof(dates)/sizeof(dates[0]); i++) {
        addEntry(dates[i], entries[i]);
    }

    viewEntries();

    return 0;
}