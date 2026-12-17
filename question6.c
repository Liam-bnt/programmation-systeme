#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdio.h>
#include <time.h>
#define BUFFER_SIZE 1024
#define PROMPT_SIZE 64
#define MAX_ARGS 64                          // Q6 : nombre maximal d'arguments
#define MS_PER_SEC 1000.0
#define NS_PER_MS 1000000.0

// Q6 : decoupe la ligne tapee en mots separes par des espaces.
// Exemple : "ls -l /tmp" donne argv[0]="ls", argv[1]="-l", argv[2]="/tmp".
// strtok modifie la chaine sur place : chaque espace devient un '\0',
// ce qui cree les mots dans le meme buffer. Le tableau doit se
// terminer par NULL : convention exigee par exec.
// Renvoie le nombre de mots trouves (0 si la ligne etait vide).

static int split_command(char *line, char *argv[MAX_ARGS])
{
int argc = 0;
char *token = strtok(line, " ");    // Q6 : premier mot

while (token != NULL && argc < MAX_ARGS - 1)
{
    argv[argc] = token;            // Q6 : on range le mot courant
    argc++;
    token = strtok(NULL, " ");     // Q6 : mot suivant
}
argv[argc] = NULL;                  // Q6 : marqueur de fin obligatoire

return argc;




}
int main(void)
{
char command[BUFFER_SIZE];
char *argv[MAX_ARGS];              // Q6 : tableau des mots de la ligne
char prompt[PROMPT_SIZE] = "enseash % ";
ssize_t n;
int status;
pid_t pid;
int argc;                          // Q6 : nombre d'arguments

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

    // Q6 : decouper la ligne en mots avant l'execution.
    // Sans cela, execlp chercherait un programme nomme "ls -l",
    // qui n'existe pas : le decoupage est le but de la question 6.
    argc = split_command(command, argv);
    if (argc == 0)   // Q6 : ligne vide, on reaffiche juste le prompt
    {
        continue;
    }

    // Start time measurement Q5
    clock_gettime(CLOCK_MONOTONIC, &start);
    pid = fork();

    if (pid == 0)
    {
        // Q6 : execvp remplace execlp. execlp prenait les arguments
        // un par un (impossible ici : on ne connait pas leur nombre
        // a l'avance), execvp prend le tableau argv[0..argc-1] suivi
        // de NULL. Comme execlp, il ne revient jamais s'il reussit.
        execvp(argv[0], argv);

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
