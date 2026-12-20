/* Demonstracao local: nao existe autenticacao real nem entrada de credenciais. */
#include <stdio.h>
#include <string.h>
#include <time.h>

static int registrar(const char *resultado) {
    const time_t agora = time(NULL);
    const struct tm *utc = agora == (time_t)-1 ? NULL : gmtime(&agora);
    char horario[21];
    if (!utc || !strftime(horario, sizeof horario, "%Y-%m-%dT%H:%M:%SZ", utc))
        return 0;

    FILE *arquivo = fopen("eventos_login_demo.csv", "a");
    if (!arquivo) return 0;
    int escrito = fprintf(arquivo, "%s,login_demo,%s\n", horario, resultado);
    int fechado = fclose(arquivo);
    return escrito >= 0 && fechado == 0;
}

int main(void) {
    char entrada[16];
    puts("LOGIN FICTICIO | Nenhum usuario ou senha sera solicitado.");
    for (;;) {
        puts("\n1 - Simular acesso permitido\n2 - Simular acesso negado\n0 - Sair");
        printf("Opcao: ");
        fflush(stdout);
        if (!fgets(entrada, sizeof entrada, stdin))
            return ferror(stdin) ? 1 : 0;
        if (!strchr(entrada, '\n') && !feof(stdin)) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
            puts("Opcao invalida.");
            continue;
        }
        entrada[strcspn(entrada, "\r\n")] = '\0';
        if (strcmp(entrada, "0") == 0) return 0;

        const char *resultado = NULL;
        if (strcmp(entrada, "1") == 0) resultado = "permitido";
        if (strcmp(entrada, "2") == 0) resultado = "negado";
        if (!resultado) {
            puts("Opcao invalida.");
            continue;
        }
        if (!registrar(resultado)) {
            fputs("Nao foi possivel salvar o evento.\n", stderr);
            return 1;
        }
        printf("Resultado simulado: %s. Evento registrado.\n", resultado);
    }
}