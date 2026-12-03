#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void readAndZipFile (char *fileName) {
    char temp;
    int ch;
    int counter = 1;
    FILE *file;
    file = fopen(fileName, "r");
    if (file == NULL) {
        fprintf(stderr, "error: cannot open file '%s'\n", fileName);
        exit(1);
    }
    
    ch = getc(file);

    temp = ch;

    while((ch = getc(file)) != EOF) {                           //https://www.tutorialspoint.com/c_standard_library/c_function_getc.htm
        if (ch == temp) {
            counter ++;
        }

        else {
            printf("%d%c", counter, temp);
            counter = 1;
            temp = ch;
        }
    }
    printf("%d%c\n", counter, temp);
    fclose(file);

}

int main (int argc, char *argv[]) {
    char *fileName = argv[1];
    readAndZipFile (fileName);
}