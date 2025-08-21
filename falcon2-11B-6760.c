//Falcon2-11B DATASET v1.0 Category: Digital Diary ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct DigitalDiary {
    char current_date[20];
    char diary[100][20];
    int diary_size;
};

void setDate(struct DigitalDiary *d, char *date) {
    strcpy(d->current_date, date);
}

void addEntry(struct DigitalDiary *d, char *date, char *text) {
    strcpy(d->diary[d->diary_size][0], date);
    strcpy(d->diary[d->diary_size][1], text);
    d->diary_size++;
}

void viewDiary(struct DigitalDiary *d) {
    for (int i = 0; i < d->diary_size; i++) {
        printf("%s - %s\n", d->diary[i][0], d->diary[i][1]);
    }
}

int getDiarySize(struct DigitalDiary *d) {
    return d->diary_size;
}

char *getEntry(struct DigitalDiary *d, char *date) {
    for (int i = 0; i < d->diary_size; i++) {
        if (strcmp(date, d->diary[i][0]) == 0) {
            return d->diary[i][1];
        }
    }
    return NULL;
}

void removeEntry(struct DigitalDiary *d, char *date) {
    for (int i = 0; i < d->diary_size; i++) {
        if (strcmp(date, d->diary[i][0]) == 0) {
            for (int j = i; j < d->diary_size - 1; j++) {
                strcpy(d->diary[j][0], d->diary[j+1][0]);
                strcpy(d->diary[j][1], d->diary[j+1][1]);
            }
            d->diary_size--;
            break;
        }
    }
}

int isEntry(struct DigitalDiary *d, char *date) {
    for (int i = 0; i < d->diary_size; i++) {
        if (strcmp(date, d->diary[i][0]) == 0) {
            return 1;
        }
    }
    return 0;
}

void setEntry(struct DigitalDiary *d, char *date, char *text) {
    for (int i = 0; i < d->diary_size; i++) {
        if (strcmp(date, d->diary[i][0]) == 0) {
            strcpy(d->diary[i][1], text);
            return;
        }
    }
    addEntry(d, date, text);
}

int main() {
    struct DigitalDiary diary;
    setDate(&diary, "Monday");
    diary.diary[0][0] = "Monday";
    diary.diary[0][1] = "I woke up early today.";
    diary.diary[1][0] = "Tuesday";
    diary.diary[1][1] = "I had a great day.";
    diary.diary[2][0] = "Wednesday";
    diary.diary[2][1] = "I went to the gym.";
    diary.diary[3][0] = "Thursday";
    diary.diary[3][1] = "I went to a concert.";
    diary.diary[4][0] = "Friday";
    diary.diary[4][1] = "I watched a movie.";
    diary.diary[5][0] = "Saturday";
    diary.diary[5][1] = "I went shopping.";
    diary.diary[6][0] = "Sunday";
    diary.diary[6][1] = "I went to a party.";

    viewDiary(&diary);

    printf("Is entry for Sunday? %s\n", isEntry(&diary, "Sunday")? "Yes" : "No");

    getEntry(&diary, "Monday");

    removeEntry(&diary, "Monday");

    viewDiary(&diary);

    printf("Is entry for Monday? %s\n", isEntry(&diary, "Monday")? "Yes" : "No");

    setEntry(&diary, "Monday", "I had a great day today.");

    viewDiary(&diary);

    printf("Is entry for Monday? %s\n", isEntry(&diary, "Monday")? "Yes" : "No");

    return 0;
}