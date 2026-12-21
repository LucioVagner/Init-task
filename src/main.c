/*
 * Lista de afazeres — Universidade Federal de Pelotas (UFPel)
 * Lúcio Vagner Carvalho Souza e Carlos Henrique Leite Bianchin
 * Programação de Computadores (M5)
 */
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "portabilidade.h"
#include "tarefas.h"

static int ler_linha(char *texto, size_t tamanho)
{
    if (!fgets(texto, tamanho, stdin))
        return 0;
    size_t n = strcspn(texto, "\r\n");
    if (!texto[n] && !feof(stdin)) {
        int c = getchar();
        if (c != '\n' && c != EOF) {
            while (c != '\n' && c != EOF)
                c = getchar();
            return -1;
        }
    }
    texto[n] = '\0';
    return 1;
}

static int ler_numero(const char *mensagem, int min, int max, int *numero)
{
    char linha[64], *fim;
    for (;;) {
        printf("%s", mensagem);
        fflush(stdout);
        int estado = ler_linha(linha, sizeof linha);
        if (!estado)
            return 0;
        if (estado > 0) {
            errno = 0;
            long n = strtol(linha, &fim, 10);
            if (fim != linha && !*fim && !errno && n >= min && n <= max) {
                *numero = (int)n;
                return 1;
            }
        }
        puts("Entrada inválida.");
    }
}

static int prioridade(int *valor)
{
    puts("1. Urgente\n2. Importante\n3. Intermediário\n4. Não importante");
    return ler_numero("Prioridade: ", 1, 4, valor);
}

static void nova_tarefa(No **lista, int *prox_id)
{
    Tarefa tarefa = {0};
    if (*prox_id == INT_MAX) {
        puts("Limite de IDs atingido.");
        return;
    }
    printf("Nome da tarefa: ");
    if (ler_linha(tarefa.titulo, sizeof tarefa.titulo) != 1 || !tarefa.titulo[0]) {
        puts("Título inválido.");
        return;
    }
    if (!prioridade(&tarefa.prioridade))
        return;
    time_t agora = time(NULL);
    struct tm *data = localtime(&agora);
    if (!data) {
        puts("Não foi possível obter a data.");
        return;
    }
    tarefa.prazo = (Data){data->tm_mday, data->tm_mon + 1, data->tm_year + 1900};
    tarefa.id = *prox_id;
    if (!inserir(lista, &tarefa)) {
        puts("Falha de alocação.");
        return;
    }
    ++*prox_id;
    printf("Tarefa criada (ID: %d).\n", tarefa.id);
}

static void listar(const No *lista)
{
    if (!lista)
        puts("Nenhuma tarefa encontrada.");
    for (; lista; lista = lista->prox) {
        const Tarefa *t = &lista->info;
        printf("ID: %d | %s | %02d/%02d/%04d | %s | %s\n",
               t->id, t->titulo, t->prazo.dia, t->prazo.mes, t->prazo.ano,
               nome_prioridade[t->prioridade], t->concluido ? "Concluído" : "Pendente");
    }
}

static void menu_editar(No **lista)
{
    int opcao, id;
    for (;;) {
        puts("\n1. Mudar prioridade\n2. Marcar como concluído\n3. Excluir\n4. Voltar");
        if (!ler_numero("Opção: ", 1, 4, &opcao) || opcao == 4)
            return;
        if (!ler_numero("ID: ", 1, INT_MAX, &id))
            return;
        No *no = buscar(*lista, id);
        if (!no) {
            puts("ID não encontrado.");
            continue;
        }
        if (opcao == 1) {
            int valor;
            if (!prioridade(&valor))
                return;
            no->info.prioridade = valor;
            puts("Prioridade alterada.");
        } else if (opcao == 2) {
            no->info.concluido = 1;
            puts("Tarefa concluída.");
        } else {
            remover(lista, id);
            puts("Tarefa removida.");
        }
    }
}

int main(void)
{
    No *lista = NULL;
    int prox_id = 1, opcao;
    inicializar_terminal();
    if (!carregar(&lista, &prox_id, "save.bin")) {
        fputs("Não foi possível ler save.bin; o arquivo será preservado.\n", stderr);
        return EXIT_FAILURE;
    }
    for (;;) {
        puts("\nINIT-TASK\n1. Criar tarefa\n2. Editar tarefa\n3. Listar tarefas\n4. Sair e salvar");
        if (!ler_numero("Opção: ", 1, 4, &opcao) || opcao == 4)
            break;
        switch (opcao) {
        case 1: nova_tarefa(&lista, &prox_id); break;
        case 2: menu_editar(&lista); break;
        case 3: listar(lista); break;
        }
    }
    int ok = salvar(lista, "save.bin");
    liberar(&lista);
    if (!ok)
        fputs("Falha ao salvar tarefas.\n", stderr);
    return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}
