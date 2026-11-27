#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ALUNOS 50
#define TAM_NOME 100

// --- PROTÓTIPOS DAS FUNÇÕES ---
void limpar_buffer();
void remover_quebra_linha(char *str);
int inicia_com_insensivel(const char *str, const char *prefixo);

void cadastrar_aluno(int matriculas[], char nomes[][TAM_NOME], float notas1[], float notas2[], float medias[], int *total);
void exibir_todos(const int matriculas[], const char nomes[][TAM_NOME], const float notas1[], const float notas2[], const float medias[], int total);
void consultar_aluno(const int matriculas[], const char nomes[][TAM_NOME], const float notas1[], const float notas2[], const float medias[], int total);
void listar_aprovados_reprovados(const int matriculas[], const char nomes[][TAM_NOME], const float medias[], int total);
void exibir_estatisticas(const int matriculas[], const char nomes[][TAM_NOME], const float medias[], int total);

// Funcionalidades Extras (Desafio)
void listar_ordenado_por_media(const int matriculas[], const char nomes[][TAM_NOME], const float notas1[], const float notas2[], const float medias[], int total);
void exibir_melhor_aluno(const int matriculas[], const char nomes[][TAM_NOME], const float medias[], int total);
void pesquisa_parcial_nome(const int matriculas[], const char nomes[][TAM_NOME], const float medias[], int total);

int main() {
    int matriculas[MAX_ALUNOS];
    char nomes[MAX_ALUNOS][TAM_NOME];
    float notas1[MAX_ALUNOS];
    float notas2[MAX_ALUNOS];
    float medias[MAX_ALUNOS];
    
    int total = 0;
    int opcao;

    do {
        printf("\n=============================================\n");
        printf("  SISTEMA DE GERENCIAMENTO DE NOTAS DA TURMA \n");
        printf("=============================================\n");
        printf("1. Cadastrar Aluno(s)\n");
        printf("2. Exibir Todos os Alunos\n");
        printf("3. Consultar Aluno por Matricula\n");
        printf("4. Listar Aprovados e Reprovados\n");
        printf("5. Exibir Estatisticas da Turma\n");
        printf("-- DESAFIOS EXTRAS --\n");
        printf("6. Listar Alunos Ordenados por Media (Crescente)\n");
        printf("7. Exibir Melhor Aluno\n");
        printf("8. Pesquisa Parcial por Nome\n");
        printf("0. Sair\n");
        printf("---------------------------------------------\n");
        printf("Escolha uma opcao: ");

        if (scanf("%d", &opcao) != 1) {
            limpar_buffer();
            opcao = -1;
        }

        switch (opcao) {
            case 1:
                cadastrar_aluno(matriculas, nomes, notas1, notas2, medias, &total);
                break;
            case 2:
                exibir_todos(matriculas, nomes, notas1, notas2, medias, total);
                break;
            case 3:
                consultar_aluno(matriculas, nomes, notas1, notas2, medias, total);
                break;
            case 4:
                listar_aprovados_reprovados(matriculas, nomes, medias, total);
                break;
            case 5:
                exibir_estatisticas(matriculas, nomes, medias, total);
                break;
            case 6:
                listar_ordenado_por_media(matriculas, nomes, notas1, notas2, medias, total);
                break;
            case 7:
                exibir_melhor_aluno(matriculas, nomes, medias, total);
                break;
            case 8:
                pesquisa_parcial_nome(matriculas, nomes, medias, total);
                break;
            case 0:
                printf("\nA encerrar o programa...\n");
                break;
            default:
                printf("\nOpcao invalida! Tente novamente.\n");
        }
    } while (opcao != 0);

    return 0;
}

// --- FUNÇÕES AUXILIARES ---

void limpar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void remover_quebra_linha(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

int inicia_com_insensivel(const char *str, const char *prefixo) {
    while (*prefixo) {
        if (tolower((unsigned char)*str) != tolower((unsigned char)*prefixo)) {
            return 0;
        }
        str++;
        prefixo++;
    }
    return 1;
}

// --- FUNCIONALIDADES OBRIGATÓRIAS ---

void cadastrar_aluno(int matriculas[], char nomes[][TAM_NOME], float notas1[], float notas2[], float medias[], int *total) {
    char continuar;

    do {
        if (*total >= MAX_ALUNOS) {
            printf("\nErro: Limite maximo de %d alunos atingido!\n", MAX_ALUNOS);
            break;
        }

        printf("\n--- CADASTRO DE ALUNO (%d/%d) ---\n", *total + 1, MAX_ALUNOS);
        
        printf("Matricula: ");
        while (scanf("%d", &matriculas[*total]) != 1) {
            printf("Matricula invalida. Digite apenas numeros: ");
            limpar_buffer();
        }
        limpar_buffer();

        printf("Nome do aluno: ");
        fgets(nomes[*total], TAM_NOME, stdin);
        remover_quebra_linha(nomes[*total]);

        printf("Nota 1: ");
        while (scanf("%f", &notas1[*total]) != 1 || notas1[*total] < 0 || notas1[*total] > 10) {
            printf("Nota invalida! Digite um valor entre 0 e 10: ");
            limpar_buffer();
        }

        printf("Nota 2: ");
        while (scanf("%f", &notas2[*total]) != 1 || notas2[*total] < 0 || notas2[*total] > 10) {
            printf("Nota invalida! Digite um valor entre 0 e 10: ");
            limpar_buffer();
        }

        medias[*total] = (notas1[*total] + notas2[*total]) / 2.0f;
        (*total)++;
        printf("Aluno cadastrado com sucesso!\n");

        if (*total >= MAX_ALUNOS) {
            printf("Limite maximo de cadastros atingido.\n");
            break;
        }

        printf("\nDeseja cadastrar outro aluno? (S/N): ");
        scanf(" %c", &continuar);
        limpar_buffer();

    } while (continuar == 'S' || continuar == 's');
}

void exibir_todos(const int matriculas[], const char nomes[][TAM_NOME], const float notas1[], const float notas2[], const float medias[], int total) {
    if (total == 0) {
        printf("\nNenhum aluno cadastrado ate ao momento.\n");
        return;
    }

    printf("\n%-10s | %-25s | %-7s | %-7s | %-7s\n", "Matricula", "Nome", "Nota 1", "Nota 2", "Media");
    printf("-------------------------------------------------------------------\n");
    for (int i = 0; i < total; i++) {
        printf("%-10d | %-25s | %-7.2f | %-7.2f | %-7.2f\n",
               matriculas[i], nomes[i], notas1[i], notas2[i], medias[i]);
    }
    printf("-------------------------------------------------------------------\n");
}

void consultar_aluno(const int matriculas[], const char nomes[][TAM_NOME], const float notas1[], const float notas2[], const float medias[], int total) {
    if (total == 0) {
        printf("\nNenhum aluno cadastrado.\n");
        return;
    }

    int mat;
    printf("\nDigite a matricula a consultar: ");
    if (scanf("%d", &mat) != 1) {
        printf("Matricula invalida!\n");
        limpar_buffer();
        return;
    }
    limpar_buffer();

    for (int i = 0; i < total; i++) {
        if (matriculas[i] == mat) {
            printf("\n--- ALUNO ENCONTRADO ---\n");
            printf("Matricula : %d\n", matriculas[i]);
            printf("Nome      : %s\n", nomes[i]);
            printf("Nota 1    : %.2f\n", notas1[i]);
            printf("Nota 2    : %.2f\n", notas2[i]);
            printf("Media     : %.2f\n", medias[i]);
            printf("Situacao  : %s\n", (medias[i] >= 7.0f) ? "Aprovado" : "Reprovado");
            return;
        }
    }

    printf("\nAluno com a matricula %d nao foi encontrado.\n", mat);
}

void listar_aprovados_reprovados(const int matriculas[], const char nomes[][TAM_NOME], const float medias[], int total) {
    if (total == 0) {
        printf("\nNenhum aluno cadastrado.\n");
        return;
    }

    printf("\n=== ALUNOS APROVADOS (Media >= 7.0) ===\n");
    int encontrou_aprovado = 0;
    for (int i = 0; i < total; i++) {
        if (medias[i] >= 7.0f) {
            printf("Matricula: %-8d | Nome: %-25s | Media: %.2f\n", matriculas[i], nomes[i], medias[i]);
            encontrou_aprovado = 1;
        }
    }
    if (!encontrou_aprovado) printf("Nenhum aluno aprovado.\n");

    printf("\n=== ALUNOS REPROVADOS (Media < 7.0) ===\n");
    int encontrou_reprovado = 0;
    for (int i = 0; i < total; i++) {
        if (medias[i] < 7.0f) {
            printf("Matricula: %-8d | Nome: %-25s | Media: %.2f\n", matriculas[i], nomes[i], medias[i]);
            encontrou_reprovado = 1;
        }
    }
    if (!encontrou_reprovado) printf("Nenhum aluno reprovado.\n");
}

void exibir_estatisticas(const int matriculas[], const char nomes[][TAM_NOME], const float medias[], int total) {
    if (total == 0) {
        printf("\nNenhum aluno cadastrado.\n");
        return;
    }

    float maior = medias[0];
    float menor = medias[0];
    float soma = 0;
    int aprovados = 0;
    int reprovados = 0;

    for (int i = 0; i < total; i++) {
        if (medias[i] > maior) maior = medias[i];
        if (medias[i] < menor) menor = medias[i];
        soma += medias[i];

        if (medias[i] >= 7.0f) {
            aprovados++;
        } else {
            reprovados++;
        }
    }

    printf("\n=== ESTATISTICAS DA TURMA ===\n");
    printf("Maior media             : %.2f\n", maior);
    printf("Menor media             : %.2f\n", menor);
    printf("Media geral da turma    : %.2f\n", soma / total);
    printf("Quantidade de aprovados : %d\n", aprovados);
    printf("Quantidade de reprovados: %d\n", reprovados);
}

// --- DESAFIOS EXTRAS ---

void listar_ordenado_por_media(const int matriculas[], const char nomes[][TAM_NOME], const float notas1[], const float notas2[], const float medias[], int total) {
    if (total == 0) {
        printf("\nNenhum aluno cadastrado.\n");
        return;
    }

    int indices[MAX_ALUNOS];
    for (int i = 0; i < total; i++) {
        indices[i] = i;
    }

    for (int i = 0; i < total - 1; i++) {
        for (int j = 0; j < total - i - 1; j++) {
            if (medias[indices[j]] > medias[indices[j + 1]]) {
                int temp = indices[j];
                indices[j] = indices[j + 1];
                indices[j + 1] = temp;
            }
        }
    }

    printf("\n=== ALUNOS ORDENADOS POR MEDIA (CRESCENTE) ===\n");
    printf("%-10s | %-25s | %-7s | %-7s | %-7s\n", "Matricula", "Nome", "Nota 1", "Nota 2", "Media");
    printf("-------------------------------------------------------------------\n");
    for (int i = 0; i < total; i++) {
        int idx = indices[i];
        printf("%-10d | %-25s | %-7.2f | %-7.2f | %-7.2f\n",
               matriculas[idx], nomes[idx], notas1[idx], notas2[idx], medias[idx]);
    }
}

void exibir_melhor_aluno(const int matriculas[], const char nomes[][TAM_NOME], const float medias[], int total) {
    if (total == 0) {
        printf("\nNenhum aluno cadastrado.\n");
        return;
    }

    int idx_melhor = 0;
    for (int i = 1; i < total; i++) {
        if (medias[i] > medias[idx_melhor]) {
            idx_melhor = i;
        }
    }

    printf("\n=== MELHOR ALUNO ===\n");
    printf("Nome      : %s\n", nomes[idx_melhor]);
    printf("Matricula : %d\n", matriculas[idx_melhor]);
    printf("Media     : %.2f\n", medias[idx_melhor]);
}

void pesquisa_parcial_nome(const int matriculas[], const char nomes[][TAM_NOME], const float medias[], int total) {
    if (total == 0) {
        printf("\nNenhum aluno cadastrado.\n");
        return;
    }

    char termo[TAM_NOME];
    printf("\nDigite o inicio do nome para pesquisar (ex: Ana): ");
    fgets(termo, TAM_NOME, stdin);
    remover_quebra_linha(termo);

    if (strlen(termo) == 0) {
        printf("Termo de pesquisa invalido.\n");
        return;
    }

    printf("\nResultado:\n");
    int encontrados = 0;
    for (int i = 0; i < total; i++) {
        if (inicia_com_insensivel(nomes[i], termo)) {
            printf("%s (Matricula: %d, Media: %.2f)\n", nomes[i], matriculas[i], medias[i]);
            encontrados++;
        }
    }

    if (encontrados == 0) {
        printf("Nenhum aluno encontrado com o inicio \"%s\".\n", termo);
    }
}