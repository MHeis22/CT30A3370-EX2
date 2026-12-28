# Project 3. Unix Shell

Functionality which at least is undone:
1. Piping
2. Redirection
3. Parallel commands

More testing might also be needed.

Parts by Manu:
I have done the following functions: main, prompt_and_read_input and get_input.

The main function just stores a char pointer array which is just the users entry. One word is one pointer. It then calls the prompt_and_read_input function which accepts the FILE from main.

The function has a while true, prints the prompts: "wish> " once every loop and then reads the user input. Argument count is calculated from the split user input.

The actual arguments are stored in the afore mentioned entries array by the function get_input. The arguments are split by a spaces or a tab. Entries are added until an arbitrary max ARRAY_LENGTH-1 value is reached. The -1 is due to a NULL which is always inserted to be the last entry, as it is necessary for the execv() function.