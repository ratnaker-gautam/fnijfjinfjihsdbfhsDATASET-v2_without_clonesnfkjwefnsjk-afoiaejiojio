//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define FILENAME_LENGTH 256
#define DATA_LENGTH 512

// A scroll of lost data, which contains the details of courtly filenames
struct LostData {
    char filename[FILENAME_LENGTH];
    char data[DATA_LENGTH];
};

// A saga of a noble endeavor, our data recovery tool
void recoverData(struct LostData *lostFiles, int count) {
    printf("Hark! The weary hearts of data, we shall revive.\n");
    for (int i = 0; i < count; i++) {
        if (strlen(lostFiles[i].data) > 0) {
            printf("Alas! Recovering %s...\n", lostFiles[i].filename);
            printf("Data: %s\n", lostFiles[i].data);
        }
    }
    printf("The twilight of despair hath ended; the data is reborn!\n");
}

// A noble gesture to add lost files into our repertoire
void addLostFile(struct LostData *lostFiles, int *count, const char *filename, const char *data) {
    if (*count < MAX_FILES) {
        strncpy(lostFiles[*count].filename, filename, FILENAME_LENGTH);
        strncpy(lostFiles[*count].data, data, DATA_LENGTH);
        (*count)++;
        printf("A new file hath been added to our collection: %s\n", filename);
    } else {
        printf("Fate hath conspired against us; the collection is full!\n");
    }
}

// The entry into Verona’s computer realm for our noble endeavor
int main() {
    struct LostData lostFiles[MAX_FILES];
    int count = 0;

    printf("Welcome, valiant user, to the realm of data salvation!\n");
    
    // Enters forbidden paths, where lost files lie
    addLostFile(lostFiles, &count, "Romeo.txt", "But, soft! What light through yonder window breaks?");
    addLostFile(lostFiles, &count, "Juliet.txt", "O, swear not by the moon, the inconstant moon...");
    addLostFile(lostFiles, &count, "LoveLetter.txt", "My bounty is as boundless as the sea.");
    addLostFile(lostFiles, &count, "FatefulMessage.txt", "For I ne'er saw true beauty till this night.");

    // Now, the fervent restoration of the lost files
    recoverData(lostFiles, count);
    
    printf("Thus concludes our tale of retrieving what was once lost!\n");
    return 0;
}