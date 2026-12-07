/* Q2: REPL */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define WELCOME_MSG "Welcome to ENSEA Tiny Shell.\nType 'exit' to quit.\n"
#define PROMPT "enseash % "
#define MAX_INPUT_SIZE 128

void print_message(const char *message) {
    if (write(STDOUT_FILENO, message, strlen(message)) == -1) {
        exit(EXIT_FAILURE);
    }
}

/* Returns the number of bytes read, 0 if the user pressed ctrl+d */
int read_input(char *input) {
    int nb_bytes = read(STDIN_FILENO, input, MAX_INPUT_SIZE - 1);
    if (nb_bytes == -1) {
        perror("read");
        exit(EXIT_FAILURE);
    }
    input[nb_bytes] = '\0';

    /* remove the '\n' added by the Enter key */
    if (nb_bytes > 0 && input[nb_bytes - 1] == '\n') {
        input[nb_bytes - 1] = '\0';
    }
    return nb_bytes;
}

void run_command(const char *command) {
    int status;
    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        /* child process becomes the command */
        execlp(command, command, NULL);
        perror(command);    /* we only get here if execlp failed */
        exit(EXIT_FAILURE);
    }

    /* parent process waits for the end of the command */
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

        if (read_input(input) == 0) {
            break;
        }
        if (strlen(input) > 0) {
            run_command(input);
        }
    }

    return EXIT_SUCCESS;
}
