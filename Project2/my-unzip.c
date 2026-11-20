// 8.10.2026
// Manu Heiskanen

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char** read_and_get_reverse(FILE *file, int* line_count) {
    char *line = NULL;
    size_t len = 0;
    ssize_t read;
    char **array = NULL;
    int count = 0;

    while ((read = getline(&line, &len, file)) != -1) {
        array = realloc(array, (count + 1) * sizeof(char *)); // This still needs error handling

        array[count] = strdup(line);
        count++;
    }

    free(line);
    fclose(file);

    *line_count = count;
    return array;
}