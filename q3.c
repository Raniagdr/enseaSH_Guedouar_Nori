/* Q3: leave the shell with the "exit" command or with ctrl+d 
Rania Guedouar and Widad Nori */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define WELCOME_MSG "Welcome to ENSEA Tiny Shell.\nType 'exit' to quit.\n"
#define PROMPT "enseash % "
#define GOODBYE_MSG "Bye bye...\n"
#define EXIT_COMMAND "exit"
#define MAX_INPUT_SIZE 128

/* Writes a message on the standard output */
void print_message(const char *message) {
    if (write(STDOUT_FILENO, message, strlen(message)) == -1) {
        exit(EXIT_FAILURE);
    }
}

/* Reads line typed by user and turns it into a C string, returns the number of bytes read, 0 if the user pressed ctrl+d */
int read_input(char *input) {
    /* keep one byte free for the final '\0' */
    int nb_bytes = read(STDIN_FILENO, input, MAX_INPUT_SIZE - 1);
    if (nb_bytes == -1) {
        perror("read");
        exit(EXIT_FAILURE);
    }
    /* read does not add the '\0' that ends a C string */
    input[nb_bytes] = '\0';

    /* remove the '\n' of the Enter key, otherwise execlp looks for "date\n" */
    if (nb_bytes > 0 && input[nb_bytes - 1] == '\n') {
        input[nb_bytes - 1] = '\0';
    }
    return nb_bytes;
}

/* Returns 1 if the user typed exactly "exit", 0 otherwise */
int is_exit_command(const char *input) {
    /* +1 to also compare the '\0': "exitt" or "exit2" must not quit */
    return strncmp(input, EXIT_COMMAND, strlen(EXIT_COMMAND) + 1) == 0;
}

/* executes command in a child process and waits for its end (a child is needed because exec replaces the calling process)
without fork, the shell itself would disappear */
void run_command(const char *command) {
    int status;
    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        /* child: becomes the command (1st arg: program to find in PATH, 2nd: argv[0]) */
        execlp(command, command, NULL);

        /* only if execlp failed, the child must stop here, otherwise it would go back to the loop as a second shell */
        perror(command);
        exit(EXIT_FAILURE);
    }

    /* parent: waits for the child to finish before showing the prompt again */
    if (wait(&status) == -1) {
        perror("wait");
        exit(EXIT_FAILURE);
    }
}

int main(void) {
    char input[MAX_INPUT_SIZE];

    print_message(WELCOME_MSG);

    while (1) {
        print_message(PROMPT);

        /* ctrl+d: end of input, no Enter was pressed so we go to a new line first */
        if (read_input(input) == 0) {
            print_message("\n");
            break;
        }
        if (is_exit_command(input)) {
            break;
        }
        /* an empty line (just Enter) is ignored */
        if (strlen(input) > 0) {
            run_command(input);
        }
    }

    print_message(GOODBYE_MSG);
    return EXIT_SUCCESS;
}
