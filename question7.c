#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdio.h>
#include <time.h>
#include <fcntl.h>
#define BUFFER_SIZE 1024
#define PROMPT_SIZE 64
#define MAX_ARGS 64
#define MS_PER_SEC 1000.0
#define NS_PER_MS 1000000.0
// Decoupe la ligne tapee en mots separes par des espaces.
// Exemple : "ls -l /tmp" donne argv[0]="ls", argv[1]="-l", argv[2]="/tmp".
// strtok modifie la chaine sur place : chaque espace devient un '\0',
// ce qui cree les mots dans le meme buffer. Le tableau doit se
// terminer par NULL : convention exigee par exec.
// Renvoie le nombre de mots trouves (0 si la ligne etait vide).
static int split_command(char *line, char *argv[MAX_ARGS])
{
int argc = 0;
char *token = strtok(line, " ");
text
Copy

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
text
Copy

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

    // Decouper la ligne en mots avant l'execution
    argc = split_command(command, argv);
    if (argc == 0)   // ligne vide, on reaffiche juste le prompt
    {
        continue;
    }

    // Start time measurement
    clock_gettime(CLOCK_MONOTONIC, &start);
    pid = fork();

    if (pid == 0)
    {
        // Q7 : detection et application des redirections.
        // On parcourt argv a la recherche des symboles '<' et '>'.
        // Le symbole et le nom de fichier qui le suit ne doivent pas
        // etre passes a execvp : on les retire de argv ensuite.
        int i, j, fd;
        for (i = 0; argv[i] != NULL; i++)
        {
            if (strcmp(argv[i], "<") == 0)
            {
                // Redirection d'entree : l'entree standard du fils
                // devient le fichier. O_RDONLY : ouverture en lecture.
                fd = open(argv[i + 1], O_RDONLY);
                if (fd < 0)
                {
                    write(STDERR_FILENO, "Error opening input file\n",
                          strlen("Error opening input file\n"));
                    _exit(1);
                }
                // dup2 copie le descripteur fd sur l'entree standard :
                // le programme execute lira ses donnees dans le fichier
                // au lieu du clavier.
                dup2(fd, STDIN_FILENO);
                close(fd);
            }
            else if (strcmp(argv[i], ">") == 0)
            {
                // Redirection de sortie : la sortie standard du fils
                // devient le fichier. O_WRONLY : ecriture seule,
                // O_CREAT : cree le fichier s'il n'existe pas,
                // O_TRUNC : le vide s'il existe deja.
                // 0644 : droits classiques (lecture pour tous,
                // ecriture pour le proprietaire).
                fd = open(argv[i + 1],
                          O_WRONLY | O_CREAT | O_TRUNC, 0644);
                if (fd < 0)
                {
                    write(STDERR_FILENO, "Error opening output file\n",
                          strlen("Error opening output file\n"));
                    _exit(1);
                }
                dup2(fd, STDOUT_FILENO);
                close(fd);
            }
            else
            {
                continue;   // mot ordinaire, rien a faire
            }

            // Retirer de argv le symbole et le nom du fichier :
            // on decale toutes les cases suivantes de deux vers
            // la gauche, puis on bouche le trou avec NULL.
            for (j = i; argv[j + 2] != NULL; j++)
                argv[j] = argv[j + 2];
            argv[j] = NULL;
            i--;   // reexaminer la position courante
        }

        execvp(argv[0], argv);

        write(STDERR_FILENO, "Command not found\n",
              strlen("Command not found\n"));

        _exit(1);
    }
    else if (pid > 0)
    {
        if (wait(&status) > 0)
        {
            // End time measurement
            clock_gettime(CLOCK_MONOTONIC, &end);

            // Calculate execution time in ms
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
