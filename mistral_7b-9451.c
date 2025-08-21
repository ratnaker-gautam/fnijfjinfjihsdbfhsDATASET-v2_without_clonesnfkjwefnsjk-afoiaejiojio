//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: irregular
#define SLEN 100
#define CHAR_SWAP(x, y) {char temp = (x); (x) = (y); (y) = temp;}

typedef struct string_tag {
    char data[SLEN];
    int len;
} string_t;

void init_string(string_t* str) {
    str->len = 0;
}

void append_char(string_t* str, char c) {
    if (str->len < SLEN) {
        str->data[str->len++] = c;
    } else {
        CHAR_SWAP(str->data[0], str->data[str->len - 1]);
        str->data[--str->len] = c;
    }
}

void append_string(string_t* str, string_t* src) {
    int i;
    if (str->len + src->len < SLEN) {
        for (i = 0; i < src->len; i++) {
            append_char(str, src->data[i]);
        }
    } else {
        for (i = 0; i < src->len; i++) {
            CHAR_SWAP(str->data[str->len - src->len + i], str->data[str->len - i]);
            str->data[--str->len] = src->data[i];
        }
        str->len += src->len;
    }
}

void print_string(string_t* str) {
    int i;
    for (i = 0; i < str->len; i++) {
        printf("%c", str->data[i]);
    }
    printf("\n");
}

int main() {
    string_t str1, str2, str3;
    init_string(&str1);
    init_string(&str2);
    init_string(&str3);

    append_char(&str1, 'H');
    append_char(&str1, 'e');
    append_char(&str1, 'l');
    append_char(&str1, 'l');
    append_char(&str1, 'o');

    append_string(&str2, &str1);
    append_char(&str2, ' ');
    append_char(&str2, 'W');
    append_char(&str2, 'o');
    append_char(&str2, 'r');
    append_char(&str2, 'l');
    append_char(&str2, 'd');

    append_string(&str3, &str2);
    append_char(&str3, '\0');

    print_string(&str1);
    print_string(&str2);
    print_string(&str3);

    return 0;
}