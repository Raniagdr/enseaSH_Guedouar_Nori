/* Q1. display a welcome message
Rania Guedouar and Widad Nori*/
#include <string.h>
#include <unistd.h>
#include <stdlib.h>

#define WELCOME_MSG "Welcome to ENSEA Tiny Shell.\nType 'exit' to quit.\n"
#define PROMPT      "enseash % "

/*write a string to standard output*/
void print_message(const char *message) {
    if (write(STDOUT_FILENO, message, strlen(message)) == -1) {
        exit(EXIT_FAILURE);
    }
}

int main(void) {
    print_message(WELCOME_MSG);
    print_message(PROMPT);
    return EXIT_SUCCESS;
}
