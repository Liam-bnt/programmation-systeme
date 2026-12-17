#ifndef MAIN_H
#define MAIN_H
#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include <time.h>
#include <sys/types.h>
#include <sys/wait.h>
// Tailles des buffers
#define BUFFER_SIZE 1024
#define PROMPT_SIZE 64
#define MAX_ARGS 64
// Constantes de conversion du temps
#define MS_PER_SEC 1000.0
#define NS_PER_MS 1000000.0
// Decoupe la ligne en mots separes par des espaces.
// Remplit argv et renvoie le nombre d'arguments.
int split_command(char *line, char *argv[MAX_ARGS]);
#endif // MAIN_H