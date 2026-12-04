#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <whatever_array.h>

typedef struct vect2 {
    long long x, y;
} vect2;

typedef struct string_arr_impl {
    char *items;
    size_t count;
    size_t capacity;
} string_arr;

typedef struct tree_arr_impl {
    vect2 *items;
    size_t count;
    size_t capacity;
} tree_arr;

int part1(const char *data, const tree_arr trees, const int width, const int height) {
    int square_cont = 0;
    // try 0..width-1 the -1 to make sure we still have space to grow
    for (int i = 0; i < trees.count; ++i) {
        int y = trees.items[i].y;
        int x = trees.items[i].x;
        if (y >= (height - 1) && x >= (width - 1))
            continue;
        ;
        int square_size = 1;
        if (data[y * width + x] != '#')
            continue;
        // try every size of the square
        while (1) {
            if ((x + square_size >= width) || (y + square_size >= height))
                break;
            // check the 4 side for #
            if ((data[(y + square_size) * width + x] == '#') &&               // bottom left
                (data[(y + square_size) * width + x + square_size] == '#') && // bottom right
                (data[y * width + x + square_size] == '#')) {                 // top right
                square_cont++;
            }
            // should be all possible sizes
            square_size++;
        }
    }

    return square_cont;
}
int part2(const char *data, const tree_arr items, const int width, const int height) {
    int square_cont = 0;


    return square_cont;
}

int main() {
    FILE *file = fopen("data.txt", "r");
    if (file == 0) {
        fprintf(stderr, "cant open file\n");
        return 1;
    }

    string_arr matrix = {0};
    tree_arr trees = {0};
    whatever_array_init(&trees, 1);
    whatever_array_init(&matrix, 1);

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
            vect2 tree = {i, height};
            whatever_array_append(&trees, tree);
        }
        width = w;
        height++;
    }
    free(line);
    fclose(file);

    //     matrix.items = "#####"
    // "#####"
    // "#####" speech
    // "#####"
    // "#####"
    //                     ;
    //     height = 5;
    //     width = 5;
    printf("%d %d\n", (int)width, (int)matrix.count);
    printf("part1: %d\n", part1(matrix.items, trees, width, height));
    printf("part2: %d\n", part2(matrix.items, trees, width, height));

    whatever_array_free(&matrix);
    whatever_array_free(&trees);
    return 0;
}
