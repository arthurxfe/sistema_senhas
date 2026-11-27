#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILA 100

// Estrutura para representar um paciente/senha
typedef struct {
    char codigo[10];      // Ex: N001, P001, U001
    char categoria[15];   // Normal, Preferencial, Urgente
    int idade;
    char genero;
    int gestante;
    int lactante;
    int necessidade_especial;
    int obesidade;
} Senha;

// Estrutura para gerenciar a fila de cada categoria de forma independente
typedef struct {
    Senha elementos[MAX_FILA];
    int inicio;
    int fim;
    int contador;
    int proximo_numero;
} Fila;

// ==========================================
// FUNCOES DE GERENCIAMENTO DE FILA (FIFO)
// ==========================================
void inicializarFila(Fila *f) {
    f->inicio = 0;
    f->fim = 0;
    f->contador = 0;
    f->proximo_numero = 1;
}

int filaVazia(Fila *f) {
    return f->contador == 0;
}

int filaCheia(Fila *f) {
    return f->contador == MAX_FILA;
}

int inserirFila(Fila *f, Senha s) {
    if (filaCheia(f)) return 0;
    f->elementos[f->fim] = s;
    f->fim = (f->fim + 1) % MAX_FILA;
    f->contador++;
    return 1;
}

int removerFila(Fila *f, Senha *s) {
    if (filaVazia(f)) return 0;
    *s = f->elementos[f->inicio];
    f->inicio = (f->inicio + 1) % MAX_FILA;
    f->contador--;
    return 1;
}

// ==========================================
// MODULO 2 — Classificacao das senhas
// ==========================================
void classificarSenha(int idade, char genero, int gestante, int lactante, int necessidade_especial, int obesidade, char *categoria_out, char *prefixo, int num, char *codigo_out) {
    // Regra URGENTE: Idade superior a 80 anos
    if (idade > 80) {
        strcpy(categoria_out, "Urgente");
        strcpy(prefixo, "U");
    } 
    // Regra PREFERENCIAL: Gestantes, lactantes, necessidades especiais, obesos, mulheres >= 60 ou homens >= 65
    else if (gestante || lactante || necessidade_especial || obesidade || 
             (toupper(genero) == 'F' && idade >= 60) || 
             (toupper(genero) == 'M' && idade >= 65)) {
        strcpy(categoria_out, "Preferencial");
        strcpy(prefixo, "P");
    } 
    // Regra NORMAL: Demais casos
    else {
        strcpy(categoria_out, "Normal");
        strcpy(prefixo, "N");
    }

    // Formata o codigo da senha independentemente por categoria (ex: N001, P002, U001)
    sprintf(codigo_out, "%s%03d", prefixo, num);
}

// ==========================================
// MODULO 1 — Registro de senhas
// ==========================================
void registrarSenhaPaciente(Fila *filaNormal, Fila *filaPreferencial, Fila *filaUrgente) {
    Senha nova_senha;
    char prefixo[5];
    int num_atribuido = 0;

    printf("\n========================================\n");
    printf("         REGISTRO DE NOVO PACIENTE      \n");
    printf("========================================\n");
    
    printf("Informe a idade do paciente: ");
    scanf("%d", &nova_senha.idade);

    printf("Informe o genero (M/F): ");
    scanf(" %c", &nova_senha.genero);

    if (toupper(nova_senha.genero) == 'F') {
        printf("A paciente esta gestante? (1-Sim / 0-Nao): ");
        scanf("%d", &nova_senha.gestante);
        printf("A paciente e lactante? (1-Sim / 0-Nao): ");
        scanf("%d", &nova_senha.lactante);
    } else {
        nova_senha.gestante = 0;
        nova_senha.lactante = 0;
    }

    printf("Apresenta necessidade especial? (1-Sim / 0-Nao): ");
    scanf("%d", &nova_senha.necessidade_especial);

    printf("Possui condicao de obesidade? (1-Sim / 0-Nao): ");
    scanf("%d", &nova_senha.obesidade);

    // Avaliacao preliminar para definir a fila correta e numero sequencial independente
    if (nova_senha.idade > 80) {
        num_atribuido = filaUrgente->proximo_numero++;
        classificarSenha(nova_senha.idade, nova_senha.genero, nova_senha.gestante, nova_senha.lactante, 
                         nova_senha.necessidade_especial, nova_senha.obesidade, 
                         nova_senha.categoria, prefixo, num_atribuido, nova_senha.codigo);
        inserirFila(filaUrgente, nova_senha);
    } else if (nova_senha.gestante || nova_senha.lactante || nova_senha.necessidade_especial || nova_senha.obesidade || 
               (toupper(nova_senha.genero) == 'F' && nova_senha.idade >= 60) || 
               (toupper(nova_senha.genero) == 'M' && nova_senha.idade >= 65)) {
        num_atribuido = filaPreferencial->proximo_numero++;
        classificarSenha(nova_senha.idade, nova_senha.genero, nova_senha.gestante, nova_senha.lactante, 
                         nova_senha.necessidade_especial, nova_senha.obesidade, 
                         nova_senha.categoria, prefixo, num_atribuido, nova_senha.codigo);
        inserirFila(filaPreferencial, nova_senha);
    } else {
        num_atribuido = filaNormal->proximo_numero++;
        classificarSenha(nova_senha.idade, nova_senha.genero, nova_senha.gestante, nova_senha.lactante, 
                         nova_senha.necessidade_especial, nova_senha.obesidade, 
                         nova_senha.categoria, prefixo, num_atribuido, nova_senha.codigo);
        inserirFila(filaNormal, nova_senha);
    }

    printf("\n[SUCESSO] Senha emitida: %s | Categoria: %s\n", nova_senha.codigo, nova_senha.categoria);
}

// ==========================================
// MODULO 4 — Painel de chamada
// ==========================================
void exibirPainel(Fila *filaNormal, Fila *filaPreferencial, Fila *filaUrgente, Senha *senhaAtual, int emAtendimento) {
    printf("\n========================================\n");
    printf("            PAINEL DE CHAMADA           \n");
    printf("========================================\n");
    if (emAtendimento) {
        printf(" > Senha em Atendimento : %s (%s)\n", senhaAtual->codigo, senhaAtual->categoria);
    } else {
        printf(" > Senha em Atendimento : Nenhum no momento\n");
    }
    printf("----------------------------------------\n");
    printf(" Pacientes aguardando em espera:\n");
    printf("  - Urgente (U)     : %d\n", filaUrgente->contador);
    printf("  - Preferencial (P): %d\n", filaPreferencial->contador);
    printf("  - Normal (N)      : %d\n", filaNormal->contador);
    printf("========================================\n");
}

// ==========================================
// MODULO 3 — Registro de atendimento
// ==========================================
void gerenciarAtendimento(Fila *filaNormal, Fila *filaPreferencial, Fila *filaUrgente, Senha *senhaAtual, int *emAtendimento) {
    int opcao;
    do {
        printf("\n--- MODULO DE ATENDIMENTO ---\n");
        printf("1. Consultar a proxima senha a ser chamada\n");
        printf("2. Registrar a chamada do paciente\n");
        printf("3. Identificar a senha em atendimento\n");
        printf("4. Finalizar o atendimento atual\n");
        printf("0. Voltar ao menu principal\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: // Consultar proxima senha respeitando precedencia
                if (!filaVazia(filaUrgente)) {
                    printf("\n[CONSULTA] Proxima senha (Urgente): %s\n", filaUrgente->elementos[filaUrgente->inicio].codigo);
                } else if (!filaVazia(filaPreferencial)) {
                    printf("\n[CONSULTA] Proxima senha (Preferencial): %s\n", filaPreferencial->elementos[filaPreferencial->inicio].codigo);
                } else if (!filaVazia(filaNormal)) {
                    printf("\n[CONSULTA] Proxima senha (Normal): %s\n", filaNormal->elementos[filaNormal->inicio].codigo);
                } else {
                    printf("\n[AVISO] Nenhuma senha aguardando na fila.\n");
                }
                break;

            case 2: // Registrar chamada do paciente
                if (*emAtendimento) {
                    printf("\n[AVISO] Finalize o atendimento atual (%s) antes de chamar o proximo.\n", senhaAtual->codigo);
                } else {
                    int sucesso = 0;
                    // Precedencia rigorosa: Urgente > Preferencial > Normal
                    if (!filaVazia(filaUrgente)) {
                        sucesso = removerFila(filaUrgente, senhaAtual);
                    } else if (!filaVazia(filaPreferencial)) {
                        sucesso = removerFila(filaPreferencial, senhaAtual);
                    } else if (!filaVazia(filaNormal)) {
                        sucesso = removerFila(filaNormal, senhaAtual);
                    }

                    if (sucesso) {
                        *emAtendimento = 1;
                        printf("\n[CHAMADA] Paciente %s (%s) chamado para guiche!\n", senhaAtual->codigo, senhaAtual->categoria);
                    } else {
                        printf("\n[AVISO] Nao ha pacientes nas filas para chamada.\n");
                    }
                }
                break;

            case 3: // Identificar senha em atendimento
                if (*emAtendimento) {
                    printf("\n[STATUS] Senha atualmente em atendimento: %s (Categoria: %s)\n", senhaAtual->codigo, senhaAtual->categoria);
                } else {
                    printf("\n[STATUS] Nenhum paciente em atendimento no momento.\n");
                }
                break;

            case 4: // Finalizar atendimento (atualiza fila logicamente)
                if (*emAtendimento) {
                    printf("\n[ATENDIMENTO CONCLUIDO] Senha %s finalizada com sucesso.\n", senhaAtual->codigo);
                    *emAtendimento = 0;
                } else {
                    printf("\n[AVISO] Nao ha atendimento ativo para finalizar.\n");
                }
                break;

            case 0:
                break;

            default:
                printf("\n[ERRO] Opcao invalida!\n");
        }
    } while (opcao != 0);
}

// Funcao Principal
int main() {
    Fila filaNormal, filaPreferencial, filaUrgente;
    inicializarFila(&filaNormal);
    inicializarFila(&filaPreferencial);
    inicializarFila(&filaUrgente);

    Senha senhaAtual;
    int emAtendimento = 0;
    int opcao;

    do {
        exibirPainel(&filaNormal, &filaPreferencial, &filaUrgente, &senhaAtual, emAtendimento);

        printf("\n=== MENU PRINCIPAL ===\n");
        printf("1. Registrar novo paciente / senha (Modulos 1 e 2)\n");
        printf("2. Gerenciar filas e chamadas (Modulos 3 e 4)\n");
        printf("0. Sair do sistema\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                registrarSenhaPaciente(&filaNormal, &filaPreferencial, &filaUrgente);
                break;
            case 2:
                gerenciarAtendimento(&filaNormal, &filaPreferencial, &filaUrgente, &senhaAtual, &emAtendimento);
                break;
            case 0:
                printf("\nEncerrando sistema de senhas. Ate logo!\n");
                break;
            default:
                printf("\nOpcao invalida. Tente novamente.\n");
        }
    } while (opcao != 0);

    return 0;
}
