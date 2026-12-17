#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdio.h>
#include <time.h>
#define BUFFER_SIZE 1024
#define PROMPT_SIZE 64
#define MAX_ARGS 64
#define MS_PER_SEC 1000.0
#define NS_PER_MS 1000000.0
// Decoupe la ligne en mots separes par des espaces
// Remplit argv et renvoie le nombre d'arguments
static int split_command(char *line, char *argv[MAX_ARGS])
{
int argc = 0;
char *token = strtok(line, " ");

while (token != NULL && argc < MAX_ARGS - 1)
{
    argv[argc] = token;
    argc++;
    token = strtok(NULL, " ");
}
argv[argc] = NULL;

return argc;




}
int main(void)
{
char command[BUFFER_SIZE];
char *argv[MAX_ARGS];
char prompt[PROMPT_SIZE] = "enseash % ";
ssize_t n;
int status;
pid_t pid;
int argc;
struct timespec start, end;
double duration;

// Afficher le texte d'accueil
write(STDOUT_FILENO, "Bienvenue dans le Shell ENSEA.\n",
      strlen("Bienvenue dans le Shell ENSEA.\n"));
write(STDOUT_FILENO, "Pour quitter, tapez 'exit'.\n",
      strlen("Pour quitter, tapez 'exit'.\n"));

while (1)
{
    // Afficher le prompt
    write(STDOUT_FILENO, prompt, strlen(prompt));

    // Lire la commande
    n = read(STDIN_FILENO, command, BUFFER_SIZE - 1);
    if (n <= 0)   // n = 0 : ctrl+d, n = -1 : erreur
    {
        write(STDOUT_FILENO, "Bye bye...\n", strlen("Bye bye...\n"));
        break;
    }

    // Remplacer le '\n' final par '\0'
    if (command[n - 1] == '\n')
        command[n - 1] = '\0';
    else
        command[n] = '\0';

    // Detecter la commande exit
    if (strcmp(command, "exit") == 0)
    {
        write(STDOUT_FILENO, "Bye bye...\n", strlen("Bye bye...\n"));
        break;
    }

    // Decouper la ligne en arguments
    argc = split_command(command, argv);
    if (argc == 0)   // ligne vide
    {
        continue;
    }

    // Demarrer la mesure du temps
    clock_gettime(CLOCK_MONOTONIC, &start);

    // Creer le processus fils
    pid = fork();

    if (pid == 0)
    {
        // Le fils execute la commande avec ses arguments
        execvp(argv[0], argv);

        // Atteint seulement si execvp a echoue
        write(STDERR_FILENO, "Command not found\n",
              strlen("Command not found\n"));
        _exit(1);
    }
    else if (pid > 0)
    {
        // Le pere attend la fin du fils
        if (wait(&status) > 0)
        {
            // Fin de la mesure du temps
            clock_gettime(CLOCK_MONOTONIC, &end);
            duration = (end.tv_sec - start.tv_sec) * MS_PER_SEC
                     + (end.tv_nsec - start.tv_nsec) / NS_PER_MS;

            // Mettre a jour le prompt avec le code de retour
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
        write(STDERR_FILENO, "Fork error\n", strlen("Fork error\n"));
    }
}

return 0;
}
