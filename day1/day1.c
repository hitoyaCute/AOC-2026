#include <stdio.h>
#include <string.h>
#define STB_DS_IMPLEMENTATION
#include <stb_ds.h>

typedef struct {
    int key;
    int value;
} IntIntmap;

void part1(const IntIntmap *const intmap) {
    // get the first 3 largest sets
    IntIntmap largest[4] = {{0, 0}, {0, 0}, {0, 0}, {0, 0}};
    for (int i = 0; i < hmlen(intmap); ++i) {
        int current = intmap[i].value;
        // put current to the 3rd largest slot if current is larger
        if (current >= largest[3].value) {
            largest[3] = intmap[i];
            // then sort everything
            for (int i = 1; i < 4; ++i) {
                IntIntmap key = largest[i];
                int j = i - 1;

                while (j >= 0 && largest[j].value < key.value) {
                    largest[j + 1] = largest[j];
                    j = j - 1;
                }
                largest[j + 1] = key;
            }
        }
    }

    long long total = 1;
    for (int i = 0; i < 3; ++i) {
        // printf("%d:%d\n", largest[i].key, largest[i].value);
        total *= largest[i].key;
    }
    printf("largest total: %lld\n", total);
}

void part2(const IntIntmap *const intmap){
    // get the first 3 smallest sets
    IntIntmap smallest[4] = {intmap[0], intmap[1], intmap[2], intmap[3]};
    for (int i = 2; i < hmlen(intmap); ++i) {
        int current = intmap[i].value;
        // put current to the 3rd smallest slot if current is larger
        if (current < smallest[0].value) {
            smallest[0] = intmap[i];
            // then sort everything
            for (int i = 1; i < 4; ++i) {
                IntIntmap key = smallest[i];
                int j = i - 1;

                while (j >= 0 && smallest[j].value < key.value) {
                    smallest[j + 1] = smallest[j];
                    j = j - 1;
                }
                smallest[j + 1] = key;
            }
        }
    }

    long long total = 1;
    for (int i = 1; i < 4; ++i) {
        printf("%d:%d\n", smallest[i].key, smallest[i].value);
        total *= smallest[i].key;
    }
    printf("smallest total: %lld\n", total);
} 

int main() {
    FILE *file = fopen("data.txt", "r");

    IntIntmap *intmap = 0;
    hmdefault(intmap, -1);

    if (file == 0) {
        fprintf(stderr, "cant open file\n");
        return 1;
    }
    char line_buf[256] = {0};
    while (fgets(line_buf, sizeof line_buf, file)) {
        line_buf[strlen(line_buf) - 1] = 0;
        int key;
        sscanf(line_buf, "%d", &key);
        // fetch
        int ref = hmget(intmap, key);
        // check if it exist
        if (ref == -1) {
            // if not exist add it
            hmput(intmap, key, 0);
            ref = 0;
        }
        // increment
        hmput(intmap, key, ref + 1);
    }

    // for (int i = 0; i < hmlen(intmap); ++i) {
    //     printf("%d:%d\n", intmap[i].key, intmap[i].value);
    // }

    part1(intmap);
    part2(intmap);

    hmfree(intmap);
    fclose(file);
    return 0;
}
