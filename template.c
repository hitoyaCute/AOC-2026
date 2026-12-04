#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    FILE *file = fopen("data.txt", "r");
    if (file == 0) {
        fprintf(stderr, "cant open file\n");
        return 1;
    }
    char *line = NULL;
    size_t cap = 0;
    ssize_t len;

    while ((len = getline(&line, &cap, file)) != -1) {
        if (len > 0 && line[len - 1] == '\n')
            line[len - 1] = 0;
        printf("%s\n", line);
    }

    free(line);
    fclose(file);
    return 0;
}
