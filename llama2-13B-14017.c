//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>

#define MAX_NAME_LEN 256
#define MAX_AGE 100

int main() {
    int ret;
    char name[MAX_NAME_LEN];
    int age;

    // Example 1: Missing Argument
    ret = get_name(NULL, "John");
    if (ret == -EINVAL) {
        printf("Error: Missing argument 'name'!\n");
    } else if (ret == -ENOENT) {
        printf("Error: No such file or directory 'John'!\n");
    } else {
        printf("Success: Got name 'John'\n");
    }

    // Example 2: Invalid Argument
    ret = get_name(name, "");
    if (ret == -EINVAL) {
        printf("Error: Invalid argument 'name' (empty string)!\n");
    } else if (ret == -ENOENT) {
        printf("Error: No such file or directory %s!\n", name);
    } else {
        printf("Success: Got name %s\n", name);
    }

    // Example 3: Out of Range
    age = get_age(name, "John", 150);
    if (age == -ERANGE) {
        printf("Error: Age %d is out of range (must be between 0 and 100)!\n", age);
    } else {
        printf("Success: Got age %d\n", age);
    }

    // Example 4: No such file or directory
    ret = get_age(name, "Jane", 150);
    if (ret == -ENOENT) {
        printf("Error: No such file or directory 'Jane'!\n");
    } else {
        printf("Success: Got age %d\n", ret);
    }

    return 0;
}

int get_name(char *name, const char *def) {
    int ret;
    if (name == NULL) {
        ret = -EINVAL;
    } else if (strlen(name) > MAX_NAME_LEN) {
        ret = -ENAMETOOLONG;
    } else {
        ret = 0;
    }
    return ret;
}

int get_age(char *name, const char *def, int max) {
    int ret;
    if (name == NULL) {
        ret = -EINVAL;
    } else if (atoi(name) < 0 || atoi(name) > max) {
        ret = -ERANGE;
    } else {
        ret = 0;
    }
    return ret;
}