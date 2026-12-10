#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#define BUFFER_SIZE 1024

int main(void)
{
    char command[BUFFER_SIZE];
    ssize_t n;
    int status;

    //Afficher le texte
    write(STDOUT_FILENO, "Bienvenue dans le Shell ENSEA.\n",
          strlen("Bienvenue dans le Shell ENSEA.\n"));
    write(STDOUT_FILENO, "Pour quitter, tapez 'exit'.\n",
          strlen("Pour quitter, tapez 'exit'.\n"));
    write(STDOUT_FILENO, "enseash % ",
          strlen("enseash % "));

    // lire la commande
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

    // Create a child process
    pid_t pid = fork();

    if (pid == 0)
    {
        execlp(command, command, NULL);

        write(STDERR_FILENO, "Command not found\n",
              strlen("Command not found\n"));

        _exit(1);
    }
    else if (pid > 0)
    {
        wait(&status);
    }
    else
    {
        write(STDERR_FILENO, "Fork error\n",
              strlen("Fork error\n"));
    }

    return 0;
}
