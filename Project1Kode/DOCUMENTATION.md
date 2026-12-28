# Project 1. Warmup to C and Unix programming
Konsta Saarilehto

The main goal was to create a program that reverses the order of lines from user input. If user gives one command line argument the input is read from a file and printed to the terminal and if user gives two command-line arguments the input is read from a file and result will be written to an output file.

The program has 4 functions. The writeList function reads user input with getline function and makes list for it and every time when program has new line the dynamic list adds one line to the list. The wordCounter variable counts the lines and every word is saved to the wordsList which is returned.

The readFile function is used when user gives one or two command line arguments. In that case we used same architecture as in writeList function but instead we read lines from a file.

The writeFile function is used when the user gives two command line arguments. The function writes the wordsList in reverse order to the given file.

The main function checks amount of command line arguments and uses right functions. If there are no command-line arguments then wordsList is printed to the terminal in reverse order. If one command line parameter is given then the main function uses readFile function. If two command line parameters are given then it uses readFile and writeFile functions and if user gives more than two command line arguments then program gives the error. In the end of main function the program frees the memory.