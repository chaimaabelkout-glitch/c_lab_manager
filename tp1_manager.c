/* tp1_manager.c
   Usage: ./tp1_manager prog1.c
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
//#include <sys/wait.h>
#include <string.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s source_file.c\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    char *source = argv[1];
    char obj[100], exe[100];
    strcpy(obj, source);
    char *dot = strrchr(obj, '.');
    if (dot) *dot = '\0';   // remove .c
    strcpy(exe, obj);
    strcat(obj, ".o");

    int status;
    pid_t p1, p2, p3;

    /* P1: Compilation */
    p1 = fork();
    if (p1 == 0) {
        execlp("gcc", "gcc", "-c", source, "-o", obj, NULL);
        perror("exec P1");
        exit(1);
    }
    waitpid(p1, &status, 0);
    if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        printf("Compilation failed.\n");
        exit(1);
    }
    printf("Compilation successful.\n");

    /* P2: Linking */
    p2 = fork();
    if (p2 == 0) {
        execlp("gcc", "gcc", obj, "-o", exe, NULL);
        perror("exec P2");
        exit(1);
    }
    waitpid(p2, &status, 0);
    if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        printf("Linking failed.\n");
        exit(1);
    }
    printf("Linking successful.\n");

    /* P3: Execution */
    p3 = fork();
    if (p3 == 0) {
        execlp(exe, exe, NULL);
        perror("exec P3");
        exit(1);
    }

    waitpid(p3, &status, 0);
    printf("\n[PARENT] Program finished: ");
    if (WIFEXITED(status))
        printf("Normal termination, exit code %d\n", WEXITSTATUS(status));
    else if (WIFSIGNALED(status))
        printf("Abnormal termination, signal %d\n", WTERMSIG(status));

    return 0;
}
