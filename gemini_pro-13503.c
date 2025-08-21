//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAX_SIGS 100  // Sounds like a wholesome number of bad boys to watch out for!

typedef struct {
    uint32_t magic;
    uint32_t size;
    char sig[0]; // The actual signature follows the header
} sig_entry_t;

sig_entry_t sigs[MAX_SIGS];
uint32_t num_sigs = 0;

// Hey there, helper function! We're gonna find that magic and signature!
int load_sigs(const char* filename) {
    FILE* fp = fopen(filename, "rb");
    if (fp == NULL) {
        return -1;  // Uh-oh, couldn't open the file!
    }
    // Reading a bunch of signatures one by one. Fasten your seatbelts, folks!
    while (fread(&sigs[num_sigs], sizeof(sig_entry_t), 1, fp) > 0) {
        num_sigs++;
        if (num_sigs >= MAX_SIGS) {
            fclose(fp);  // We've had enough signatures for today, thank you very much!
            return -2;  // Oops, too many signatures. We're feeling overwhelmed!
        }
    }
    fclose(fp);  // We've read all the signatures. Time to close shop!
    return 0;  // Mission accomplished! We've loaded all the signatures into our array.
}

// Ready, set, scan! Let's check if this file is squeaky clean or not!
int scan_file(const char* filename) {
    FILE* fp = fopen(filename, "rb");  // Opening the file for inspection.
    if (fp == NULL) {
        return -1;  // Hmm, couldn't open the file. That's not good.
    }
    fseek(fp, 0, SEEK_END);  // Zooming to the end of the file in one swift move.
    long file_size = ftell(fp);  // Now we know how big this file is.
    fseek(fp, 0, SEEK_SET);  // Back to the beginning, we go!

    // Time to compare our signatures with the file contents. Let's do the twist!
    for (int i = 0; i < num_sigs; i++) {
        for (long pos = 0; pos <= file_size - sigs[i].size; pos++) {
            if (memcmp(&sigs[i].sig, &fp[pos], sigs[i].size) == 0) {  // Bingo! We found a match!
                fclose(fp);  // No need to keep the file open anymore.
                return i;  // Returning the index of the matching signature.
            }
        }
    }
    fclose(fp);  // Closing the file, since we didn't find anything naughty.
    return -2;  // Looks like this file is clean. Hooray!
}

int main(int argc, char** argv) {
    if (argc != 3) {
        printf("Usage: %s <signatures_file> <target_file>\n", argv[0]);
        return -1;  // Oops, wrong number of arguments.
    }
    // Loading the signatures into our trusty array. Let's get ready to rumble!
    if (load_sigs(argv[1]) != 0) {  // Hmm, something went wrong while loading the signatures.
        printf("Error loading signatures.\n");
        return -2;
    }
    // Scanning the target file. Fingers crossed for a clean bill of health!
    int result = scan_file(argv[2]);  // Let's see if we can find any naughty bits.
    switch (result) {
        case -1:  // Oh no, couldn't open the target file!
            printf("Error opening target file.\n");
            break;
        case -2:  // Phew! The target file seems to be clean.
            printf("No signatures found in %s.\n", argv[2]);
            break;
        default:  // Alas, we found a match. Time to sound the alarm!
            printf("Signature #%d found in %s.\n", result, argv[2]);
            break;
    }
    return 0;  // Mission accomplished! We've scanned the file and reported our findings.
}