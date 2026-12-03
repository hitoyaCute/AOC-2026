#include <stdio.h>
#include <string.h>

int main() {
    FILE *file = fopen("data.txt", "r");
    if (file == 0) {
        fprintf(stderr, "cant open file\n");
        return 1;
    }
    char line_buf[256] = {0};
    while (fgets(line_buf, sizeof line_buf, file)) {
        line_buf[strlen(line_buf) - 1] = 0;
        printf("%s\n", line_buf);
    }
    fclose(file);
    return 0;
}
