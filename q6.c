/* Q6: execute commands with arguments, for example "hostname -i" or "ls -l"
Rania Guedouar and Widad Nori */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/wait.h>

#define WELCOME_MSG "Welcome to ENSEA Tiny Shell.\nType 'exit' to quit.\n"
#define PROMPT "enseash % "
#define GOODBYE_MSG "Bye bye...\n"
#define EXIT_COMMAND "exit"
#define MAX_INPUT_SIZE 128
#define MAX_PROMPT_SIZE 64
#define MS_PER_SEC 1000
#define NS_PER_MS 1000000
#define MAX_ARGS 32
#define ARG_SEPARATOR " "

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

    /* remove the '\n' of the Enter key, otherwise the last word would be "date\n" */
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

/* Splits the input into words and puts them in args (args[0] is the program, then its arguments).
Returns the number of words. args ends with NULL because execvp needs it to know where the array stops */
int parse_args(char *input, char *args[]) {
    int nb_args = 0;
    /* strtok replaces each space by '\0' in input and returns a pointer to the start of each word */
    char *word = strtok(input, ARG_SEPARATOR);

    /* keep one place for the final NULL */
    while (word != NULL && nb_args < MAX_ARGS - 1) {
        args[nb_args] = word;
        nb_args++;
        /* NULL means: continue in the same string as before */
        word = strtok(NULL, ARG_SEPARATOR);
    }
    args[nb_args] = NULL;
    return nb_args;
}

/* Gets the current time. CLOCK_MONOTONIC is not affected if the date of the computer is changed */
void get_time(struct timespec *time) {
    if (clock_gettime(CLOCK_MONOTONIC, time) == -1) {
        perror("clock_gettime");
        exit(EXIT_FAILURE);
    }
}

/* Returns the time between start and end in milliseconds */
long elapsed_ms(struct timespec start, struct timespec end) {
    /* timespec is split in 2 parts: seconds and nanoseconds, we convert both into ms */
    return (end.tv_sec - start.tv_sec) * MS_PER_SEC + (end.tv_nsec - start.tv_nsec) / NS_PER_MS;
}

/* executes command in a child process and waits for its end (a child is needed because exec replaces the calling process)
without fork, the shell itself would disappear.
Returns the status given by wait, which tells how the child ended */
int run_command(char *args[]) {
    int status;
    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        /* child: becomes the command. execvp takes an array (v) because we don't know the number of arguments in advance */
        execvp(args[0], args);

        /* only if execvp failed, the child must stop here, otherwise it would go back to the loop as a second shell */
        perror(args[0]);
        exit(EXIT_FAILURE);
    }

    /* parent: waits for the child to finish before showing the prompt again */
    if (wait(&status) == -1) {
        perror("wait");
        exit(EXIT_FAILURE);
    }
    return status;
}

/* Shows the prompt with [exit:N|Tms] if the command ended normally, or [sign:N|Tms] if it was killed by a signal */
void print_prompt_with_status(int status, long duration) {
    char prompt[MAX_PROMPT_SIZE];

    /* snprintf only builds the string in memory (no output), the display is still done by write */
    if (WIFEXITED(status)) {
        snprintf(prompt, MAX_PROMPT_SIZE, "enseash [exit:%d|%ldms] %% ", WEXITSTATUS(status), duration);
    } else if (WIFSIGNALED(status)) {
        snprintf(prompt, MAX_PROMPT_SIZE, "enseash [sign:%d|%ldms] %% ", WTERMSIG(status), duration);
    } else {
        snprintf(prompt, MAX_PROMPT_SIZE, "%s", PROMPT);
    }
    print_message(prompt);
}

int main(void) {
    char input[MAX_INPUT_SIZE];
    char *args[MAX_ARGS];
    int status = 0;
    long duration = 0;
    struct timespec start, end;
    /* before the first command there is no status to show */
    int command_executed = 0;

    print_message(WELCOME_MSG);

    while (1) {
        if (command_executed) {
            print_prompt_with_status(status, duration);
        } else {
            print_message(PROMPT);
        }

        /* ctrl+d: end of input, no Enter was pressed so we go to a new line first */
        if (read_input(input) == 0) {
            print_message("\n");
            break;
        }
        /* an empty line (or only spaces) gives 0 words: nothing to execute */
        if (parse_args(input, args) == 0) {
            continue;
        }
        /* we test args[0] so that "exit" with spaces around also works */
        if (is_exit_command(args[0])) {
            break;
        }

        /* time is measured just before and just after the execution of the command */
        get_time(&start);
        status = run_command(args);
        get_time(&end);

        duration = elapsed_ms(start, end);
        command_executed = 1;
    }

    print_message(GOODBYE_MSG);
    return EXIT_SUCCESS;
}
