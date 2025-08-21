//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMENTS 100
#define MAX_LENGTH 256

typedef struct {
    char comment[MAX_LENGTH];
} Comment;

char* analyze_sentiment(char *text) {
    static const char *positive_words[] = {"good", "great", "happy", "love", "excellent", NULL};
    static const char *negative_words[] = {"bad", "sad", "hate", "terrible", "awful", NULL};
    int pos_count = 0, neg_count = 0;

    char *word = strtok(text, " ");
    while (word != NULL) {
        for (int i = 0; positive_words[i] != NULL; i++) {
            if (strcmp(word, positive_words[i]) == 0) {
                pos_count++;
            }
        }
        for (int i = 0; negative_words[i] != NULL; i++) {
            if (strcmp(word, negative_words[i]) == 0) {
                neg_count++;
            }
        }
        word = strtok(NULL, " ");
    }

    if (pos_count > neg_count) {
        return "Positive";
    } else if (neg_count > pos_count) {
        return "Negative";
    } else {
        return "Neutral";
    }
}

void read_comments(Comment *comments, int *num_comments) {
    printf("Enter comments (type 'exit' to stop):\n");
    for (*num_comments = 0; *num_comments < MAX_COMMENTS; (*num_comments)++) {
        printf("Comment %d: ", *num_comments + 1);
        fgets(comments[*num_comments].comment, MAX_LENGTH, stdin);
        comments[*num_comments].comment[strcspn(comments[*num_comments].comment, "\n")] = '\0'; // Remove newline

        if (strcmp(comments[*num_comments].comment, "exit") == 0) {
            break;
        }
    }
}

void analyze_all_comments(Comment *comments, int num_comments) {
    printf("\nSentiment Analysis Results:\n");
    for (int i = 0; i < num_comments; i++) {
        printf("Comment %d: '%s' - Sentiment: %s\n", i + 1, comments[i].comment, analyze_sentiment(comments[i].comment));
    }
}

int main() {
    Comment comments[MAX_COMMENTS];
    int num_comments;

    read_comments(comments, &num_comments);
    analyze_all_comments(comments, num_comments);

    return 0;
}