Question1 :
On cherche à afficher un message de bienvenue, les instructions permettant de quitter le shell ainsi que le prompt enseash %.
Pour réaliser cet affichage, on appelle la fonction write() (car on a pas le droit au printf) qui prend trois arguments :
- Le descripteur de fichier STDOUT_FILENO, correspondant à la sortie standard.
- La chaîne de caractères que nous souhaitons afficher.
- Le nombre d’octets à écriremesurer grace à la fonction strlen().
Nous utilisons les bibliothèques unistd.h et string.h, permettant respectivement d’accéder aux fonctions write() et strlen().
Une fois le programme réalisé, nous le compilons à l’aide de la commande suivante :
gcc -x c question1 -o enseash
Après exécution, nous constatons que les messages et le prompt s’affichent bien.

Question 2:
Question1 :
On cherche à afficher un message de bienvenue, les instructions permettant de quitter le shell ainsi que le prompt enseash %.
Pour réaliser cet affichage, on appelle la fonction write() (car on a pas le droit au printf) qui prend trois arguments :
- Le descripteur de fichier STDOUT_FILENO, correspondant à la sortie standard.
- La chaîne de caractères que nous souhaitons afficher.
- Le nombre d’octets à écriremesurer grace à la fonction strlen().
Nous utilisons les bibliothèques unistd.h et string.h, permettant respectivement d’accéder aux fonctions write() et strlen().
Une fois le programme réalisé, nous le compilons à l’aide de la commande suivante :
gcc -x c question1 -o enseash
Après exécution, nous constatons que les messages et le prompt s’affichent bien.

Question 2 :
a) On cherche à faire en sorte que l’utilisateur doit saisir une commande, puis l’exécuter et de revenir au prompt pour saisir une nouvelle commande.
Pour récupérer la commande saisie par l’utilisateur, nous utilisons l’appel de la fonction read(), qui prend trois arguments :
- Le descripteur STDIN_FILENO, correspondant à l’entrée standard (descripteur 0).
- Un tableau de caractères command, permettant de stocker la commande saisie.
- Le nombre maximal d’octets à lire.
Attention : On doit définir une taille de mémoire de 1024 octets pour stocker la commande. La fonction read() renvoie le nombre d’octets effectivement lus, que nous stockons dans une variable n.
Lorsque l’utilisateur valide sa commande en appuyant sur Entrée, le caractère \n est également enregistré. Nous remplaçons donc ce caractère par \0 afin d’obtenir une chaîne de caractères exploitable en langage C.

b)
Pour exécuter la commande sans interrompre notre shell, nous utilisons trois fonctions étudiées en cours : fork(), execlp() et wait().
La fonction fork() permet de créer un processus fils en dupliquant le processus père. Elle fonctionne avec :
- pid = 0 : nous sommes dans le processus fils.
- pid > 0 : nous sommes dans le processus père.
- pid = -1 : une erreur est survenue lors de la création du processus.
Dans le processus fils, nous utilisons la fonction execlp(). Lp permet de remplacer le programme courant par la commande saisie. Cette fonction permet notamment de rechercher automatiquement le programme dans les répertoires.
Dans le processus père, nous utilisons la fonction wait() afin d’attendre la fin de l’exécution du processus fils. Cette synchronisation permet d’éviter que le shell ne reprenne la main avant la fin de la commande.
En cas d’échec de l’exécution, un message d’erreur est affiché sur la sortie d’erreur standard STDERR_FILENO, puis le processus fils est terminé à l’aide de la fonction _exit().

c)
Afin de permettre l’exécution successive de plusieurs commandes, nous devons intégrer les étapes précédentes dans une boucle while.
Le message d’accueil reste en dehors de cette boucle afin de n’être affiché qu’une seule fois au démarrage du shell.
Le système fonctionne bien et correspond au principe du REPL (Read–Eval–Print Loop).

Question 3:

Pour exécuter plusieurs commandes successivement et gérer la sortie, nous intégrons la lecture et l'exécution dans une boucle infinie while (1). 
Le message d'accueil reste en dehors de cette boucle afin de n'être affiché qu'une seule fois, et le prompt enseash % est déplacé à l'intérieur de la boucle pour être réaffiché après chaque commande.
La saisie se fait toujours avec read() qui renvoie le nombre d'octets lus dans n. Lorsque l'utilisateur appuie sur <ctrl>+d, le terminal envoie un EOF : read() renvoie alors 0. Nous testons donc if (n <= 0) (0 pour le Ctrl+D, -1 pour une erreur) : on affiche "vous quittez le Shell ENSEA" avec write() puis on quitte la boucle avec break.
Après avoir retiré le \n final (if (command[n - 1] == '\n') command[n - 1] = '\0';), nous comparons la commande saisie avec strcmp(command, "exit") == 0. En cas d'égalité, on affiche de nouveau "vous quittez le Shell ENSEA" puis break.
Le break interrompt la boucle while, le programme atteint alors return 0; et le processus shell se termine : on retombe sur le prompt $.
L'exécution de la commande elle-même (fork(), execlp(), wait()) reste identique à la question 2.
Une fois le programme réalisé, nous le compilons à l'aide de la commande suivante :
gcc -x c code.c -o enseash
Après exécution, nous constatons qu'en tapant exit ou en appuyant sur <ctrl>+d, le shell affiche bien "vous quittez le Shell ENSEA" puis se termine.

Question 4:
On cherche maintenant à afficher le code de retour où le signal de terminaison de la commande précédente dans le prompt.
Pour cela, nous exploitons la variable status, renseignée lors de l'appel à la fonction wait(status).
Les macros WIFEXITED et WEXITSTATUS permettent respectivement de vérifier si le processus fils s'est terminé normalement et de récupérer son code de retour.
Dans le cas d'une interruption par un signal, on utilise les macros WIFSIGNALED et WTERMSIG afin d'identifier le signal responsable de la terminaison.
Enfin, nous utilisons la fonction snprintf() pour modifier le contenu du prompt, avant de l'afficher grace à la fonction write() lors de l'itération suivante.
 
Question 5:
On cherche ensuite à mesurer le temps d'exécution d'une commande afin de l'afficher dans le prompt.
Pour cela, on utilise la fonction clock_gettime() associée à l'horloge CLOCK_MONOTONIC. Une première mesure est effectuée avant la création du processus fils avec fork(), puis une seconde après sa terminaison avec wait().
La différence entre ces deux mesures permet de déterminer la durée d'exécution. Celle-ci est ensuite convertie en millisecondes.
Enfin, on modifie le prompt à l'aide de la fonction snprintf() afin d'afficher simultanément le code de retour ou le signal de terminaison ainsi que le temps d'exécution de la commande précédente.

Question 6 :
Jusqu’à présent, notre Shell permettait uniquement d’exécuter des commandes simples, sans arguments. Par exemple, lorsque nous saisissions la commande ls -l, le Shell cherchait un programme portant le nom complet « ls -l », ce qui provoquait une erreur.
Pour résoudre ce problème, nous avons créé une fonction split_command() permettant de découper la commande saisie en plusieurs mots à l’aide de la fonction strtok(). Chaque mot est ensuite stocké dans un tableau argv, tandis que la variable argc permet de connaître le nombre de mots récupérés. Nous ajoutons également la valeur NULL à la fin du tableau pour indiquer la fin des arguments.
Nous avons ensuite remplacé la fonction execlp() par execvp(), qui permet de transmettre directement un tableau d’arguments sans avoir besoin de connaître leur nombre à l’avance.
Enfin, nous avons ajouté une condition permettant d’ignorer les commandes vides. Notre Shell est désormais capable d’exécuter des commandes comportant plusieurs arguments, comme ls -l ou echo Bonjour.

Question 7 : 
L’objectif de cette question est d’ajouter la gestion des redirections d’entrée et de sortie à notre Shell. Cela permet de lire des données depuis un fichier ou d’enregistrer le résultat d’une commande dans un fichier plutôt que de l’afficher dans le terminal.
Pour cela, nous avons ajouté la bibliothèque <fcntl.h>. Dans le processus fils, nous parcourons le tableau argv afin de détecter les symboles de redirection < et >.
Dans le cas d’une redirection d’entrée, nous ouvrons le fichier en lecture seule grâce à la fonction open(). Nous utilisons ensuite dup2() pour remplacer l’entrée standard par le fichier ouvert. Le programme récupère ainsi ses données depuis le fichier plutôt que depuis le clavier.
Dans le cas d’une redirection de sortie, nous ouvrons le fichier en écriture seule. Si celui-ci n’existe pas, il est créé. Dans le cas contraire, son ancien contenu est effacé. Nous utilisons également dup2() pour rediriger la sortie standard vers ce fichier.
Une fois la redirection effectuée, nous retirons le symbole de redirection et le nom du fichier du tableau argv, car ils ne doivent pas être transmis à la fonction execvp().
Il est important d’effectuer ces modifications uniquement dans le processus fils afin de ne pas modifier les entrées et les sorties du Shell principal.
Notre Shell permet désormais de gérer les redirections d’entrée et de sortie. Certaines améliorations restent cependant possibles, notamment la gestion des redirections sans nom de fichier ou sans espace autour des symboles.


