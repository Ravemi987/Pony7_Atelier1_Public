// Compilation :
// gcc -m32 -fno-stack-protector -z execstack -no-pie -O0 vuln.c -o vuln

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>

void sigsegv_handler(int sig) {
    (void)sig;
    _exit(139);
}

void copier_donnee(const char *arg) {
    char buffer[84];
    printf("BUFFER_ADDR=%p\n", (void*)buffer);
    fflush(stdout);

    strcpy(buffer, arg);
    printf("Donnees copiees : %s\n", buffer);
}

int main(int argc, char **argv) {
    signal(SIGSEGV, sigsegv_handler);
    signal(SIGILL, sigsegv_handler);
    if (argc > 1) {
        copier_donnee(argv[1]);
    }
    printf("Fin normale du programme.\n");
    return 0;
}
