/* Q2. REPL*/
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h> /*perror*/
#include <sys/wait.h>

#define WELCOME_MSG  "Welcome to ENSEA Tiny Shell.\nType 'exit' to quit.\n"
#define PROMPT       "enseash % "
#define BUFFER_SIZE  128

/*write a string to standard output*/
void print_message(const char *message) {
    if (write(STDOUT_FILENO, message, strlen(message)) == -1) {
        exit(EXIT_FAILURE);
    }
}

/*Read one line typed by the user into buffer, returns the number of bytes read (0 means end of input, ie <ctrl>+d)
the trailing '\n' is replaced by '\0' so the string can be passed to exec*/
ssize_t read_command(char *buffer, size_t size) {
    ssize_t bytes_read = read(STDIN_FILENO, buffer, size-1);
    if (bytes_read == -1) {
        perror("read");
        exit(EXIT_FAILURE);
    }
    buffer[bytes_read] = '\0';
    if (bytes_read > 0 && buffer[bytes_read - 1] == '\n') {
        buffer[bytes_read - 1] = '\0';
    }
    return bytes_read;
}

/*Run a command without arguments in a child process*/
void execute_command(const char *command) {
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }
    if (pid == 0) {
        /*child : replace this process with the command (searched in PATH)*/
        execlp(command, command, (char *)NULL);
        /*only if exec failed*/
        perror(command);
        exit(EXIT_FAILURE);
    }
    /*parent : wait for the child to finish before showing the prompt again */
    int status;
    if (wait(&status) == -1) {
        perror("wait");
        exit(EXIT_FAILURE);
    }
}

int main(void) {
    char command[BUFFER_SIZE];

    print_message(WELCOME_MSG);
    while (1) {
        print_message(PROMPT);
        if (read_command(command, BUFFER_SIZE) == 0) {
            break;/*end of input*/
        }
        if (strlen(command) == 0) {
            continue;  /* user just pressed Enter */
        }
        execute_command(command);
    }
    return EXIT_SUCCESS;
}
