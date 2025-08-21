//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define NUM_THREADS 4

typedef struct {
    char *line;
    int thread_id;
} ThreadData;

void *parse_line(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    char *line = data->line;
    int id = data->thread_id;

    printf("Thread %d processing line: %s", id, line);
    
    // Simple C syntax parser example for comments and strings
    char *ptr = line;
    while (*ptr) {
        // Skip whitespace
        if (isspace(*ptr)) {
            ptr++;
            continue;
        }
        
        // Detect comments
        if (*ptr == '/' && *(ptr + 1) == '/') {
            printf("Thread %d found single-line comment: %s\n", id, ptr);
            break; // End of line
        } else if (*ptr == '/' && *(ptr + 1) == '*') {
            char *comment_end = strstr(ptr + 2, "*/");
            if (comment_end) {
                printf("Thread %d found multi-line comment: %.*s\n", 
                        id, (int)(comment_end - ptr + 2), ptr);
                ptr = comment_end + 2; // Move past comment
                continue;
            }
        }

        // Detect strings
        if (*ptr == '\"') {
            char *string_end = strchr(ptr + 1, '\"');
            if (string_end) {
                printf("Thread %d found string: %.*s\n", 
                        id, (int)(string_end - ptr + 1), ptr);
                ptr = string_end + 1; // Move past string
                continue;
            }
        }

        ptr++;
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData data[NUM_THREADS];
    char *lines[] = {
        "int main() {",
        "    // This is a comment",
        "    printf(\"Hello, World!\"); /* Inline comment */",
        "    return 0;",
        "}",
        NULL // Ending NULL to signify the end of lines
    };
    
    int line_count = 0;
    
    while (lines[line_count] != NULL) {
        line_count++;
    }

    // Create threads to parse lines
    for (int i = 0; i < line_count; i++) {
        data[i % NUM_THREADS].line = lines[i];
        data[i % NUM_THREADS].thread_id = i % NUM_THREADS;

        if (i % NUM_THREADS == 0 && i != 0) {
            for (int j = 0; j < NUM_THREADS; j++) {
                pthread_join(threads[j], NULL);
            }
        }

        pthread_create(&threads[i % NUM_THREADS], NULL, parse_line, (void *)&data[i % NUM_THREADS]);
        
        if(i == line_count - 1) {
            for (int j = 0; j < (i % NUM_THREADS) + 1; j++) {
                pthread_join(threads[j], NULL);
            }
        }
    }

    printf("Parsing complete.\n");
    return 0;
}