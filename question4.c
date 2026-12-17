#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdio.h>                         // Q4

#define BUFFER_SIZE 1024
#define PROMPT_SIZE 64                     // Q4

int main(void)
{
    char command[BUFFER_SIZE];
    char prompt[PROMPT_SIZE] = "enseash % "; // Q4
    ssize_t n;
    int status;
    pid_t pid;

    // Display welcome messages
    write(STDOUT_FILENO, "Bienvenue dans le Shell ENSEA.\n",
          strlen("Bienvenue dans le Shell ENSEA.\n"));

    write(STDOUT_FILENO, "Pour quitter, tapez 'exit'.\n",
          strlen("Pour quitter, tapez 'exit'.\n"));

    while (1)
    {
        // Display the updated prompt (Q4)
        write(STDOUT_FILENO, prompt, strlen(prompt));

        // Read the command
        n = read(STDIN_FILENO, command, BUFFER_SIZE - 1);

        if (n <= 0)
        {
            write(STDOUT_FILENO, "vous quittez le Shell ENSEA\n",
                  strlen("vous quittez le Shell ENSEA\n"));
            break;
        }

        // Remove the newline
        if (command[n - 1] == '\n')
            command[n - 1] = '\0';
        else
            command[n] = '\0';

        // Exit command
        if (strcmp(command, "exit") == 0)
        {
            write(STDOUT_FILENO, "vous quittez le Shell ENSEA\n",
                  strlen("vous quittez le Shell ENSEA\n"));
            break;
        }

        pid = fork();

        if (pid == 0)
        {
            execlp(command, command, NULL);

            write(STDERR_FILENO, "Command not found\n",
                  strlen("Command not found\n"));

            _exit(1);
        }
        else if (pid > 0)
        {
            // Wait for the child and update the prompt (Q4)
            if (wait(&status) > 0)
            {
                if (WIFEXITED(status))
                {
                    snprintf(prompt, PROMPT_SIZE,
                             "enseash [exit:%d] %% ",
                             WEXITSTATUS(status));
                }
                else if (WIFSIGNALED(status))
                {
                    snprintf(prompt, PROMPT_SIZE,
                             "enseash [sign:%d] %% ",
                             WTERMSIG(status));
                }
            }
        }
        else
        {
            write(STDERR_FILENO, "Fork error\n",
                  strlen("Fork error\n"));
        }
    }

    return 0;
}
