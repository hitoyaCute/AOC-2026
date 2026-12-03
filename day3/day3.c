#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <whatever_array.h>

typedef struct string_arr_impl {
    char *items;
    size_t count;
    size_t capacity;
} string_arr;

void part1(const char *data, const int width, const int height) {
    int square_cont = 0;
    // try 0..width-1 the -1 to make sure we still have space to grow
    for (int y = 0; y < (height - 1); ++y) {
        for (int x = 0; x < (width - 1); ++x) {
            int square_size = 1;
            if (data[y * width + x] != '#')
                continue;
            // try every size of the square
            while (1) {
                if ((x + square_size >= width) || (y + square_size >= height)) break;
                // check the 4 side for #
                if ((data[(y + square_size) * width + x] == '#') &&               // bottom left
                    (data[(y + square_size) * width + x + square_size] == '#') && // bottom right
                    (data[y * width + x + square_size] == '#')) {                 // top right
                    // printf("x: %d, y: %d, size: %d\n", x,               y,               square_size);
                    // printf("x: %d, y: %d, size: %d\n", x,               y + square_size, square_size);
                    // printf("x: %d, y: %d, size: %d\n", x + square_size, y,               square_size);
                    // printf("x: %d, y: %d, size: %d\n", x + square_size, y + square_size, square_size);
                    // printf("x: %d, y: %d, size: %d\n\n", width,         height,          square_size);
                    square_cont++;
                }
                // should be all possible sizes
                square_size++;
            }
        }
    }

    printf("part1: %d\n", square_cont);
}
void part2(const char *data, int width, int height) {}

int main() {
    FILE *file = fopen("data.txt", "r");
    if (file == 0) {
        fprintf(stderr, "cant open file\n");
        return 1;
    }

    string_arr matrix = {0};
    whatever_array_init(&matrix, 256);

    char *line = NULL;
    size_t cap = 0;
    int width = 0;
    int height = 0;
    ssize_t w;

    // save to a matrix
    while ((w = getline(&line, &cap, file)) != -1) {
        line[--w] = 0; // --width to remove the new line code
        // printf("%s\n", line);
        for (ssize_t i = 0; i < w; ++i) {
            whatever_array_append(&matrix, line[i]);
        }
        width = w;
        height++;
    }
    free(line);
    fclose(file);

//     matrix.items = "#####"
// "#####"
// "#####"
// "#####"
// "#####"
//                     ;
//     height = 5;
//     width = 5;
    printf("%d %d\n", (int)width, (int)matrix.count);
    part1(matrix.items, width, height);
    part2(matrix.items, width, height);

    whatever_array_free(&matrix);
    return 0;
}
