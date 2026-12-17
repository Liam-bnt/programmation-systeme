#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdio.h>
#include <time.h>

#define BUFFER_SIZE 1024
#define PROMPT_SIZE 64
#define MS_PER_SEC 1000.0
#define NS_PER_MS 1000000.0

int main(void)
{
    char command[BUFFER_SIZE];
    char prompt[PROMPT_SIZE] = "enseash % ";
    ssize_t n;
    int status;
    pid_t pid;

    struct timespec start, end; 
    double duration;

    // Display welcome messages
    write(STDOUT_FILENO, "Bienvenue dans le Shell ENSEA.\n",
          strlen("Bienvenue dans le Shell ENSEA.\n"));

    write(STDOUT_FILENO, "Pour quitter, tapez 'exit'.\n",
          strlen("Pour quitter, tapez 'exit'.\n"));

    while (1)
    {
        write(STDOUT_FILENO, prompt, strlen(prompt));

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

        if (strcmp(command, "exit") == 0)
        {
            write(STDOUT_FILENO, "vous quittez le Shell ENSEA\n",
                  strlen("vous quittez le Shell ENSEA\n"));
            break;
        }

        // Start time measurement Q5
        clock_gettime(CLOCK_MONOTONIC, &start);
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
            if (wait(&status) > 0)
            {
                // End time measurement (Q5)
                clock_gettime(CLOCK_MONOTONIC, &end);

                // Calculate execution time in ms (Q5)
                duration = (end.tv_sec - start.tv_sec) * MS_PER_SEC
                         + (end.tv_nsec - start.tv_nsec) / NS_PER_MS;

                if (WIFEXITED(status))
                {
                    snprintf(prompt, PROMPT_SIZE,
                             "enseash [exit:%d|%.0fms] %% ",
                             WEXITSTATUS(status), duration);
                }
                else if (WIFSIGNALED(status))
                {
                    snprintf(prompt, PROMPT_SIZE,
                             "enseash [sign:%d|%.0fms] %% ",
                             WTERMSIG(status), duration);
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
