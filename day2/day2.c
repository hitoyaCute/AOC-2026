#include <stdio.h>
#include <string.h>
#include <whatever_array.h>

typedef struct string_arr_impl {
    char *items;
    size_t count;
    size_t capacity;
} string_arr;

const char wayp[] = "roygbv";

void part1(const char *inp) {
    int step = 0;
    for (size_t i = 0; inp[i] != 0; ++i) {
        while (wayp[++step % (sizeof wayp - 1)] != inp[i])
            ;
    }
    printf("%d\n", step);
}
void part2(const char *inp) {
    // rearange
    // roygbv
    int r_count = 0;
    int o_count = 0;
    int y_count = 0;
    int g_count = 0;
    int b_count = 0;
    int v_count = 0;
    for (int i = 0; inp[i] != 0; ++i) {
        if (inp[i] == 'r')
            r_count++;
        if (inp[i] == 'o')
            o_count++;
        if (inp[i] == 'y')
            y_count++;
        if (inp[i] == 'g')
            g_count++;
        if (inp[i] == 'b')
            b_count++;
        if (inp[i] == 'v')
            v_count++;
    }

    // construct a array of strings
    string_arr new = {0};
    whatever_array_init(&new, 1);

    for (int i = 0; i < r_count; ++i)
        whatever_array_append(&new, 'r');
    for (int i = 0; i < v_count; ++i)
        whatever_array_append(&new, 'v');
    for (int i = 0; i < b_count; ++i)
        whatever_array_append(&new, 'b');
    for (int i = 0; i < g_count; ++i)
        whatever_array_append(&new, 'g');
    for (int i = 0; i < y_count; ++i)
        whatever_array_append(&new, 'y');
    for (int i = 0; i < o_count; ++i)
        whatever_array_append(&new, 'o');
    whatever_array_append(&new, 0);

    // then count
    part1(new.items);
    whatever_array_free(&new);
}

int main(void) {
    FILE *file = fopen("data.txt", "r");
    if (file == 0) {
        fprintf(stderr, "cant open file\n");
        return 1;
    }
    char line_buf[0xffff] = {0};
    while (fgets(line_buf, sizeof line_buf, file)) {
        line_buf[strlen(line_buf) - 1] = 0;
    }
    {
        printf("part1: ");
        part1(line_buf);

        // const char line_buf[] = "groovyyoyo";

        printf("part2: ");
        part2(line_buf);
    }
    fclose(file);
    return 0;
}
