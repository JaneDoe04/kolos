#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    FILE *f;

    f = fopen("wynik.txt", "w");
    fprintf(f, "Krok A: Inicjalizacja (Rodzic)\n");
    fclose(f);

    if (fork() == 0) {
        f = fopen("wynik.txt", "a");
        fprintf(f, "Krok B: Przetwarzanie (Potomek)\n");
        fclose(f);
        return 0;
    } else {
        wait(NULL);
        f = fopen("wynik.txt", "a");
        fprintf(f, "Krok C: Koniec (Rodzic)\n");
        fclose(f);
    }

    f = fopen("wynik.txt", "r");
    char c;
    while ((c = fgetc(f)) != EOF) {
        putchar(c);
    }
    fclose(f);

    return 0;
}
