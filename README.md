# programmation-systeme
#include <unistd.h>
#include <string.h>

#define BUFFER_SIZE 1024

int main(void)
{
    char command[BUFFER_SIZE];
    ssize_t n;

    write(STDOUT_FILENO, "Bienvenue dans le Shell ENSEA.\n",
          strlen("Bienvenue dans le Shell ENSEA.\n"));

    write(STDOUT_FILENO, "Pour quitter, tapez 'exit'.\n",
          strlen("Pour quitter, tapez 'exit'.\n"));

    write(STDOUT_FILENO, "enseash % ",
          strlen("enseash % "));

    // Read the command
    n = read(STDIN_FILENO, command, BUFFER_SIZE - 1);

    if (n <= 0)
    {
        return 0;
    }

    // Remove the newline
    if (command[n - 1] == '\n')
    {
        command[n - 1] = '\0';
    }
    else
    {
        command[n] = '\0';
    }

    // Display the command for testing
    write(STDOUT_FILENO, "Commande saisie : ",
          strlen("Commande saisie : "));

    write(STDOUT_FILENO, command, strlen(command));
    write(STDOUT_FILENO, "\n", 1);

    return 0;
}
