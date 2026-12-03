// Author: Konsta Saarilehto
// Date: 20.11.2026

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

char **writeList(int *wordCounter) {
    char **wordsList = malloc(1 * sizeof(char *));
    if (wordsList == NULL) {
        fprintf(stderr, "malloc failed\n");
        exit(1);
    }
    char *line = NULL;
    size_t len = 0;
    *wordCounter = 0;
    while (getline(&line, &len, stdin) != -1) {
        if (*wordCounter > 0) {
            char **temp = realloc(wordsList, (*wordCounter + 1) * sizeof(char *));  //make list dynamic by add one line
            if (temp == NULL) {
                fprintf(stderr, "malloc failed\n");
                exit(1);
            }
            wordsList = temp;
        }

        wordsList[*wordCounter] = malloc(strlen(line) + 1);
        if (wordsList[*wordCounter] == NULL) {
            fprintf(stderr, "malloc failed\n");
            exit(1);
        }
        strcpy(wordsList[*wordCounter], line);
        (*wordCounter)++;
    }
    free(line);
    return wordsList;
}

char **readFile(char *fileName, int *wordCounter) {
    FILE *file;
    file = fopen(fileName, "r");
    if (file == NULL) {
        fprintf(stderr, "error: cannot open file '%s'\n", fileName);
        exit(1);
    }
   char **wordsList = malloc(1 * sizeof(char *));
    if (wordsList == NULL) {
        fprintf(stderr, "malloc failed\n");
        exit(1);
    }
    char *line = NULL;
    size_t len = 0;
    *wordCounter = 0;
    while (getline(&line, &len, file) != -1) {
        if (*wordCounter > 0) {
            char **temp = realloc(wordsList, (*wordCounter + 1) * sizeof(char *));  //reading file and add one more line for every new word
            if (temp == NULL) {
                fprintf(stderr, "malloc failed\n");
                exit(1);
            }
            wordsList = temp;
        }

        wordsList[*wordCounter] = malloc(strlen(line) + 1);
        if (wordsList[*wordCounter] == NULL) {
            fprintf(stderr, "malloc failed\n");
            exit(1);
        }
        strcpy(wordsList[*wordCounter], line);
        (*wordCounter)++;
    }
    free(line);
    fclose(file);
    return wordsList;
}

void writeFile(char **wordsList, char *fileName, int wordCounter) {
    FILE *file = fopen(fileName, "w");
    if (file == NULL) {
        fprintf(stderr, "error: cannot open file '%s'\n", fileName);
        exit(1);
    }

    for (int i = wordCounter - 1; i >= 0; i--) {                //writing to file in reverse order
        fprintf(file, "%s", wordsList[i]);
    }
    fclose(file);
}

int main(int argc, char *argv[]) {
    char **wordsList = NULL;
    int wordCounter = 0;
    int i = 0;

    if (argc == 1) {                                            //if no parameters
        wordsList = writeList(&wordCounter);                    //take the returned word count

        for (i = wordCounter - 1; i >= 0; i--) {                //printing in reverse order
            printf("%s", wordsList[i]);
        }
    }

    else if (argc == 2) {                                       //if one parameter
        wordsList = readFile(argv[1], &wordCounter);

        for (i = wordCounter - 1; i >= 0; i--) {                //by using word counter list every word that user wrote from last to first
            printf("%s", wordsList[i]);
        }
    }

    else if (argc == 3) {                                       //if two parameter
        if (strcmp(argv[1], argv[2]) == 0) {                    //if input and output files are the same file
            fprintf(stderr, "Input and output file must differ\n");
            exit(1);
        }
        wordsList = readFile(argv[1], &wordCounter);
        writeFile(wordsList, argv[2], wordCounter);
    }

    else if (argc > 3) {                                        //if three or more parameters
        fprintf(stderr, "usage: reverse <input> <output>\n");
        exit(1);
    }

    if (wordsList != NULL) {
        for (int i = 0; i < wordCounter; i++) {                 //free word list
            free(wordsList[i]);
        }
        free(wordsList);
    }

return 0;
}