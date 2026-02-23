#include <string.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char *data;
    size_t len;
    size_t cap;
} string_t;

string_t string_new() {
    size_t cap = 16;
    char *data = (char*)malloc(cap * sizeof(char));
    data[0] = '\0';
    string_t string = { data, 0, cap };
    return string;
}

void string_free(string_t *self) {
    free(self->data);
    self->data = NULL;
    self->cap = 0;
    self->len = 0;
}

size_t calculate_cap(size_t capacity, size_t len) {
    while (capacity < len) capacity <<= 1;
    return capacity;
}

void string_push(string_t *self, char c) {
    size_t new_len = self->len + 1;

    if (new_len >= self->cap) {
        self->cap = calculate_cap(self->cap, new_len + 1);
        self->data = realloc(self->data, self->cap);
    }

    self->data[self->len] = c;
    self->data[new_len] = '\0';
    self->len = new_len;
}

void string_append(string_t *self, char *str) {
    for (int i = 0; i < strlen(str); i++) {
        string_push(self, str[i]);
    }
}

string_t string_from(char *s) {
    string_t str = string_new();
    string_append(&str, s);
    return str;
}

char* string_cstr(string_t *self) {
    return self->data;
}

void string_print(string_t *self) {
    printf("buf: \"%s\"\n", self->data);
    printf("len: %zu\n", self->len);
    printf("cap: %zu\n", self->cap);
}

int main() {
    string_t str = string_from("hello");
    string_append(&str, " world!");
    string_print(&str);
    string_free(&str);

    return 0;
}
