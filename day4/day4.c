#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <whatever_array.h>

typedef struct str_arr {
    char **items;
    size_t count;
    size_t capacity;
} Str_array;

typedef struct str {
    char *items;
    size_t count;
    size_t capacity;
} str;

// helper that try to fit first p content
//
// 1 if it fits
// 0 if not
char fits_firstp(const char *input, int size, int p) {
    // number of instruction
    for (int ins = 0; ins < p; ++ins) {
        // first reference per check cycle
        char want = 0;
        for (int i = ins; i < size; i += p) {
            if (input[i] == '?')
                continue;
            if (want == 0)
                want = input[i];
            else if (want != input[i])
                return 0;
        }
    }
    return 1;
}

int part1(const Str_array barcodes) {
    int instruction_count = 0;

    // test and try approach
    for (int i = 0; i < barcodes.count; ++i) {
        int n = strlen(barcodes.items[i]);
        int p = 1;
        while (p < n && !fits_firstp(barcodes.items[i], n, p))
            p++;
        instruction_count += p;
    }
    return instruction_count;
}

long long part2(const str barcodes) {
    long long instruction_count = 1;
    int n = strlen(barcodes.items);

    while (instruction_count < n && !fits_firstp(barcodes.items, n, instruction_count))
        instruction_count++;

    return instruction_count;
}

const char *test1[] = {"rgbrgbrgbr", "?rv", "o??v???y", "??bg?v??", "??b?????", "???"};
const char *test2 = "rro??"
                    "?g"
                    "?g???"
                    "??r?????"
                    "??g?"
                    "??"
                    "yy?v?o"
                    "???v"
                    "b?g??"
                    "?y??v?or"
                    "????r?o"
                    "??"
                    "?????"
                    "?r??v?r";
int main() {
    FILE *file = fopen("data.txt", "r");
    if (file == 0) {
        fprintf(stderr, "cant open file\n");
        return 1;
    }

    Str_array barcodes;
    // for part 2
    str large_bar_code;
    whatever_array_init(&barcodes, 1);
    whatever_array_init(&large_bar_code, 256);

    char *line = NULL;
    size_t cap = 0;
    ssize_t len;

    while ((len = getline(&line, &cap, file)) != -1) {
        if (len > 0 && line[len - 1] == '\n')
            line[len - 1] = 0;
        whatever_array_append(&barcodes, strdup(line));
        for (int i = 0; line[i] != 0; ++i)
            whatever_array_append(&large_bar_code, line[i]);
    }
    free(line);
    fclose(file);

    {
        // Str_array barcodes = {(char **)test1, sizeof test1 / sizeof *test1, sizeof test1 / sizeof *test1};
        printf("part1: %d\n", part1(barcodes));
        // str large_bar_code = {(char *)test2, strlen(test2), strlen(test2)};
        printf("part2: %lld", part2(large_bar_code));
    }

    for (int i = 0; i < barcodes.count; ++i)
        free(barcodes.items[i]);
    whatever_array_free(&barcodes);
    whatever_array_free(&large_bar_code);
    return 0;
}
