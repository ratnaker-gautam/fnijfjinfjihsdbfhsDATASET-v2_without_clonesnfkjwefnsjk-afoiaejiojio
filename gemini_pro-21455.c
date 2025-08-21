//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUF_SIZE 1024

typedef struct {
    char *str;
    int len;
} String;

String *str_new(const char *str) {
    String *s = malloc(sizeof(String));
    if (!s) return NULL;
    s->str = strdup(str);
    if (!s->str) {
        free(s);
        return NULL;
    }
    s->len = strlen(str);
    return s;
}

void str_free(String *s) {
    if (!s) return;
    free(s->str);
    free(s);
}

String *str_append(String *s, const char *str) {
    if (!s) return str_new(str);
    char *new_str = malloc(s->len + strlen(str) + 1);
    if (!new_str) return NULL;
    strcpy(new_str, s->str);
    strcat(new_str, str);
    free(s->str);
    s->str = new_str;
    s->len = strlen(new_str);
    return s;
}

String *str_replace(String *s, const char *find, const char *replace) {
    if (!s) return NULL;
    char *new_str = malloc(s->len + strlen(replace) - strlen(find) + 1);
    if (!new_str) return NULL;
    char *p = strstr(s->str, find);
    if (!p) return s;
    int i = 0;
    while (p) {
        strncpy(new_str + i, s->str + i, p - s->str);
        i += p - s->str;
        strcpy(new_str + i, replace);
        i += strlen(replace);
        p = strstr(p + strlen(find), find);
    }
    strcpy(new_str + i, s->str + i);
    free(s->str);
    s->str = new_str;
    s->len = strlen(new_str);
    return s;
}

int main() {
    char buf[BUF_SIZE];
    String *s = str_new("");
    while (fgets(buf, BUF_SIZE, stdin)) {
        s = str_append(s, buf);
    }
    s = str_replace(s, "\\n", "\n");
    s = str_replace(s, "\\t", "\t");
    printf("%s", s->str);
    str_free(s);
    return 0;
}