# Project 1. Warmup to C and Unix programming
Manu Heiskanen

The task was to create a program called reverse. The program must be possible to invoke in the following ways:
1. prompt> ./reverse
    Users input to terminal is reversed to terminal.
2. prompt> ./reverse input.txt
    Input file is read and reversed to terminal.
3. prompt> ./reverse input.txt output.txt
    Users input file is reversed and written to output file.

My program has three functions, main, read_and_get_reverse as well as write_file. Main gets input arguments from user and does 1, 2 or 3 based on the amount of arguments. If too many arguments are used, the program gives an error about proper usage and exits.

For cases 1, 2 and 3, the file is read in function read_and_get_reverse. The files contents are read into an array using getline. Realloc is used to allocate memory for the array. The count of lines is kept for reversal.

Reversal is done for all cases in the same way. The array is printed row by row starting from the bottom, using the line_count variable. This could be made neater with an dedicated function. File writing in case 3 is done in function write_file, which in a similar way reverses the array row by row in reverse using the line_count number.

The code has no problems when ran using valgrind. It does not break for long inputs or files, which were a requirement.