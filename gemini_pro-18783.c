//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: innovative
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>

#define OPT_FILE "/etc/boot.conf"
#define OPT_BUF_SIZE 4096

typedef struct {
    char *key;
    char *value;
} opt_entry_t;

typedef struct {
    size_t size;
    opt_entry_t *entries;
} opt_arr_t;

static opt_arr_t *opt_arr_new(void)
{
    opt_arr_t *arr = malloc(sizeof(opt_arr_t));
    if (!arr)
        return NULL;
    arr->size = 0;
    arr->entries = NULL;
    return arr;
}

static void opt_arr_free(opt_arr_t *arr)
{
    if (!arr)
        return;
    for (size_t i = 0; i < arr->size; i++) {
        free(arr->entries[i].key);
        free(arr->entries[i].value);
    }
    free(arr->entries);
    free(arr);
}

static int opt_arr_add(opt_arr_t *arr, char *key, char *value)
{
    if (!arr || !key || !value)
        return -1;
    arr->entries = realloc(arr->entries, (arr->size + 1) * sizeof(opt_entry_t));
    if (!arr->entries)
        return -1;
    arr->entries[arr->size].key = strdup(key);
    arr->entries[arr->size].value = strdup(value);
    if (!arr->entries[arr->size].key || !arr->entries[arr->size].value)
        return -1;
    arr->size++;
    return 0;
}

static int opt_arr_load(opt_arr_t *arr, const char *file)
{
    int fd;
    char buf[OPT_BUF_SIZE];
    char *key, *value;

    if (!arr || !file)
        return -1;
    fd = open(file, O_RDONLY);
    if (fd < 0)
        return -1;
    while (read(fd, buf, OPT_BUF_SIZE) > 0) {
        key = strtok(buf, "=");
        if (!key)
            continue;
        value = strtok(NULL, "\n");
        if (!value)
            continue;
        if (opt_arr_add(arr, key, value) < 0) {
            close(fd);
            return -1;
        }
    }
    close(fd);
    return 0;
}

int main(int argc, char **argv)
{
    opt_arr_t *arr;
    int i;

    arr = opt_arr_new();
    if (!arr)
        return -1;
    if (opt_arr_load(arr, OPT_FILE) < 0) {
        opt_arr_free(arr);
        return -1;
    }
    for (i = 0; i < arr->size; i++) {
        printf("%s = %s\n", arr->entries[i].key, arr->entries[i].value);
    }
    opt_arr_free(arr);
    return 0;
}