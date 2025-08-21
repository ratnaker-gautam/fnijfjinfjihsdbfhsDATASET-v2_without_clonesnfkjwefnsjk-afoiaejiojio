//MISTRAL-7B DATASET v1.0 Category: Spam Detection System ; Style: sophisticated
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_EMAIL_LENGTH 256
#define MAX_WORDS 10
#define WORD_LENGTH 20

struct Word {
    char word[WORD_LENGTH + 1];
    int count;
};

int main() {
    char email[MAX_EMAIL_LENGTH];
    char words[MAX_WORDS][WORD_LENGTH + 1];
    struct Word word_stats[MAX_WORDS];
    int i, j, word_count = 0;

    fgets(email, sizeof(email), stdin);
    email[strcspn(email, "\n")] = '\0'; // remove newline character

    for (i = 0, j = 0; i < strlen(email); i++) {
        if (isalpha(email[i]) || email[i] == '_' || email[i] == '-') {
            if (j >= WORD_LENGTH) {
                words[word_count][WORD_LENGTH] = '\0';
                int found = 0;
                for (int k = 0; k < word_count; k++) {
                    if (strcmp(words[k], words[word_count]) == 0) {
                        found = 1;
                        word_stats[k].count++;
                        break;
                    }
                }
                if (!found) {
                    strcpy(words[word_count], "");
                    strncpy(words[word_count], &email[i], WORD_LENGTH);
                    strcpy(words[word_count] + strlen(words[word_count]), " ");
                    word_stats[word_count].count = 1;
                    word_count++;
                }
                j = 0;
            } else {
                words[word_count][j++] = tolower(email[i]);
            }
        }
    }

    printf("Email contents:\n");
    for (i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i], word_stats[i].count);
    }

    int spam = 0;
    for (i = 0; i < word_count; i++) {
        if (strcmp(words[i], "viagra") == 0 || strcmp(words[i], "cialis") == 0 || strcmp(words[i], "levitra") == 0) {
            spam += word_stats[i].count;
        }
    }

    if (spam > 2) {
        printf("This email is likely spam.\n");
    } else {
        printf("This email is likely not spam.\n");
    }

    return 0;
}