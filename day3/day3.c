#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <whatever_array.h>

typedef struct string_arr_impl {
    char *items;
    size_t count;
    size_t capacity;
} string_arr;

int is_tree(const char *data, int width, int height, int y, int x) {
    if (x < 0 || x >= width || y < 0 || y >= height)
        return 0;
    return data[y * width + x] == '#';
}

int part1(const char *data, const int width, const int height) {
    int square_cont = 0;
    // try 0..width-1 the -1 to make sure we still have space to grow
    for (int y = 0; y < (height - 1); ++y) {
        for (int x = 0; x < (width - 1); ++x) {
            int square_size = 1;
            if (!is_tree(data, width, height, y, x))
                continue;
            // try every size of the square
            while (1) {
                if ((x + square_size >= width) || (y + square_size >= height))
                    break;
                // check the 4 side for #
                if (is_tree(data, width, height, y + square_size, x) &&               // bottom left
                    is_tree(data, width, height, y + square_size, x + square_size) && // bottom right
                    is_tree(data, width, height, y, x + square_size)) {               // top right
                    square_cont++;
                }
                // should be all possible sizes
                square_size++;
            }
        }
    }

    return square_cont;
}

int part2(const char *data, int width, int height) {
    int square_cont = 0;
    // try 0..width-1 the -1 to make sure we still have space to grow
    for (int y = 0; y < (height - 1); ++y) {
        for (int x = 0; x < (width - 1); ++x) {
            if (!is_tree(data, width, height, y, x))
                continue;
            // try every size of the square
            for (int square_size = 1; (x + square_size < width) && (y + square_size < height); ++square_size) {
                // try each rows
                for (int off = 0; off <= x && y + off + square_size < height; ++off) {
                    // a   b    a
                    //              b
                    // c   d  c
                    //            d
                    if (is_tree(data, width, height, y + off, x + square_size) && // b top right
                        is_tree(data, width, height, y + square_size, x - off) && // c bottom right
                        is_tree(data, width, height, y + off + square_size, x + square_size - off) // d bottom left
                    ) {
                        square_cont++;
                    }
                }
            }
        }
    }

    return square_cont;
}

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

    /////////// test
    // whatever_array_free(&matrix);
    // matrix.items = "#######"
    //                "#######"
    //                "#######"
    //                "#######"
    //                "#######"
    //                "#######"
    //                "#######";
    // height = 7;
    // width = 7;
    ////////// test end
    printf("%d %d\n", (int)width, (int)matrix.count);
    printf("part1: %d\n", part1(matrix.items, width, height));
    printf("part2: %d\n", part2(matrix.items, width, height));

    if (matrix.count != 0)
        whatever_array_free(&matrix);
    return 0;
}
