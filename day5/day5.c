#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <whatever_array.h>

#define STB_DS_IMPLEMENTATION
#include "stb_ds.h"

typedef struct LLSet {
    long long key;
} LLSet;

typedef struct LLArray {
    long long *items;
    size_t count;
    size_t capacity;
} LLArray;

typedef enum {
    TOKEN_EOF = 0,
    TOKEN_APPEND,
    TOKEN_MUL,
    TOKEN_DIV,
    TOKEN_REPLACE,
    TOKEN_OCT,
    TOKEN_BKSP,
} token_type_t;

typedef struct Token {
    union {
        unsigned int as_int;
        unsigned char as_digit;
        struct {
            char from;
            char to;
        } as_replace;
    } value;
    token_type_t type;
} token_t;

typedef struct Calc {
    token_t *items;
    size_t count;
    size_t capacity;
} Calc;

// press a single button on the current display value
long long apply(long long displ, token_t token) {
    switch (token.type) {
    case TOKEN_EOF:
        break;
    case TOKEN_APPEND:
        displ = displ * 10 + token.value.as_digit;
        break;
    case TOKEN_MUL:
        displ *= token.value.as_int;
        break;
    case TOKEN_DIV:
        displ /= token.value.as_int;
        break;
    case TOKEN_REPLACE: {
        char buf[32];
        snprintf(buf, sizeof buf, "%lld", displ);
        for (char *p = buf; *p; ++p)
            if (*p - '0' == token.value.as_replace.from)
                *p = '0' + token.value.as_replace.to;
        displ = strtoll(buf, NULL, 10);
        break;
    }
    case TOKEN_OCT: {
        long long res = 0, place = 1;
        for (; displ; displ /= 8, place *= 10)
            res += (displ % 8) * place;
        displ = res;
        break;
    }
    case TOKEN_BKSP:
        displ /= 10;
        break;
    }
    return displ;
}

long long sum_keys(const LLSet *set) {
    long long sum = 0;
    for (ptrdiff_t i = 0; i < hmlen(set); ++i)
        sum += set[i].key;
    return sum;
}

// every value reachable with at most 3 presses
void part1(const Calc *calc) {
    LLSet *seen = NULL;
    hmputs(seen, (LLSet){0});

    for (size_t a = 0; a < calc->count; ++a) {
        long long va = apply(0, calc->items[a]);
        hmputs(seen, (LLSet){va});

        for (size_t b = 0; b < calc->count; ++b) {
            long long vb = apply(va, calc->items[b]);
            hmputs(seen, (LLSet){vb});

            for (size_t c = 0; c < calc->count; ++c)
                hmputs(seen, (LLSet){apply(vb, calc->items[c])});
        }
    }

    printf("'%lld'\n", sum_keys(seen));
    hmfree(seen);
}

// every value reachable with any number of presses
void part2(const Calc *calc) {
    LLSet *seen = NULL;
    LLArray queue = {0};
    whatever_array_init(&queue, 16);

    long long total = 0;
    long long start = 0;
    hmputs(seen, (LLSet){start});
    whatever_array_append(&queue, start);

    for (size_t head = 0; head < queue.count; ++head) {
        long long cur = queue.items[head];
        for (size_t i = 0; i < calc->count; ++i) {
            long long next = apply(cur, calc->items[i]);
            if (next < 0 || next > 9999 || hmgeti(seen, next) >= 0)
                continue;
            hmputs(seen, (LLSet){next});
            total += next; // sum on first discovery
            whatever_array_append(&queue, next);
        }
    }

    printf("'%lld'\n", total);
    hmfree(seen);
    whatever_array_free(&queue);
}

void die_at(const char *line, int i) {
    fprintf(stderr, "unexpected token at %d: '%c' (0x%x)\n", i, line[i], (unsigned char)line[i]);
    exit(1);
}

int is_digit(char c) { return isdigit((unsigned char)c); }

unsigned int parse_uint(const char *line, int *i) {
    unsigned int n = 0;
    while (is_digit(line[*i]))
        n = n * 10 + (line[(*i)++] - '0');
    return n;
}

// input looks like: [9] [*9] [/2] [1->9] [oct] [bksp]
void parse(Calc *calc, const char *line) {
    int i = 0;
    while (line[i]) {
        if (line[i] == ' ') {
            i++;
            continue;
        }
        if (line[i] != '[')
            die_at(line, i);
        i++; // skip [

        token_t tok = {0};
        if (is_digit(line[i]) && line[i + 1] == '-') {
            tok.type = TOKEN_REPLACE;
            tok.value.as_replace.from = line[i] - '0';
            i += 3; // skip digit and ->
            if (!is_digit(line[i]))
                die_at(line, i);
            tok.value.as_replace.to = line[i++] - '0';
        } else if (is_digit(line[i])) {
            tok.type = TOKEN_APPEND;
            tok.value.as_digit = line[i++] - '0';
        } else if (line[i] == '*' || line[i] == '/') {
            tok.type = line[i] == '*' ? TOKEN_MUL : TOKEN_DIV;
            i++;
            tok.value.as_int = parse_uint(line, &i);
        } else if (strncmp(line + i, "oct", 3) == 0) {
            tok.type = TOKEN_OCT;
            i += 3;
        } else if (strncmp(line + i, "bksp", 4) == 0) {
            tok.type = TOKEN_BKSP;
            i += 4;
        } else {
            die_at(line, i);
        }

        if (line[i] != ']')
            die_at(line, i);
        i++; // skip ]
        whatever_array_append(calc, tok);
    }
}

void print_tok(const Calc *calc) {
    for (size_t i = 0; i < calc->count; ++i) {
        const token_t *t = &calc->items[i];
        if (i != 0)
            printf(" ");
        switch (t->type) {
        case TOKEN_EOF:
            break;
        case TOKEN_APPEND:
            printf("[%d]", t->value.as_digit);
            break;
        case TOKEN_MUL:
            printf("[*%u]", t->value.as_int);
            break;
        case TOKEN_DIV:
            printf("[/%u]", t->value.as_int);
            break;
        case TOKEN_REPLACE:
            printf("[%d->%d]", t->value.as_replace.from, t->value.as_replace.to);
            break;
        case TOKEN_OCT:
            printf("[oct]");
            break;
        case TOKEN_BKSP:
            printf("[bksp]");
            break;
        }
    }
    printf("\n");
}

int main(void) {
    FILE *file = fopen("data.txt", "r");
    if (!file) {
        fprintf(stderr, "cant open file\n");
        return 1;
    }

    char *line = NULL;
    size_t cap = 0;
    ssize_t len = getline(&line, &cap, file);
    fclose(file);
    if (len < 0) {
        fprintf(stderr, "empty file\n");
        free(line);
        return 1;
    }
    if (len > 0 && line[len - 1] == '\n')
        line[len - 1] = 0;

    Calc calc = {0};
    whatever_array_init(&calc, 1);

    printf("%s\n", line);
    parse(&calc, line);
    printf("calc: ");
    print_tok(&calc);

    part1(&calc);
    part2(&calc);

    whatever_array_free(&calc);
    free(line);
    return 0;
}
