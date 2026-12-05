#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PECAS 15

#define RESET "\033[0m"
#define LARANJA "\033[38;5;208m"
#define AMARELO "\033[38;5;220m"
#define VERDE "\033[38;5;82m"
#define VERMELHO "\033[38;5;196m"
#define CINZA "\033[38;5;250m"
#define CIANO "\033[38;5;45m"

typedef struct Peca Peca;
// Dados de cada componente encontrado em uma nave.
struct Peca{
    char nome[40];
    int raridade;     
    int conservacao;    
    float valor;
    int recuperada;
};

typedef struct Jogador Jogador;
// Informações que mudam ao longo da partida.
struct Jogador{
    float creditos;
    int reputacao;
    int nivel;
    int pecasVendidas;
    int navesRecebidas;
    int ocorrencias;
};

// Limpa o terminal para organizar as telas.
void limparTela() {
    system("clear");
}

// Espera o ENTER para o jogador ler a mensagem.
void pausar() {
    char linha[8];
    printf("\nPressione ENTER para continuar...");
    fgets(linha, sizeof(linha), stdin);
}

// Lê uma opção e valida se está dentro do intervalo permitido.
int lerInteiro(char *mensagem, int minimo, int maximo) {
    char linha[10];
    char *fim;
    long valor;
    while (1) {
        printf("%s", mensagem);
        if (!fgets(linha, sizeof(linha), stdin)) return minimo;
        valor = strtol(linha, &fim, 10);
        while (*fim == ' ' || *fim == '\t') fim++;
        if (fim != linha && (*fim == '\n' || *fim == '\0') && valor >= minimo && valor <= maximo)
            return (int)valor;
        printf("%sEntrada inválida. Digite um número entre %d e %d.%s\n", VERMELHO, minimo, maximo, RESET);
    }
}

void moldura(const char *titulo) {
    printf("%s======================================================================%s\n", LARANJA, RESET);
    printf("%s| %s |%s\n", LARANJA, titulo, RESET);
    printf("%s======================================================================%s\n", LARANJA, RESET);
}

void cabecalho() {
    printf("%s=======================================================================%s\n", LARANJA, RESET);
    printf("%s             FERRO-VELHO INTERGALÁCTICO%s\n", AMARELO, RESET);
    printf("%s=======================================================================%s\n", LARANJA, RESET);
}

void telaInicial() {
    limparTela();
    cabecalho();
    printf("\n                 .       *          .       *\n");
    printf("          *          .       _________       .\n");
    printf("                       ___/  _   _  \\___\n");
    printf("              ________/___  |_| |_|  ___\\________\n");
    printf("             /  O     O   \\________/   O     O   \\\n");
    printf("             \\___________________________________/\n");
    printf("\n%s                 O QUE É LIXO PODE VALER UMA FORTUNA.%s\n", AMARELO, RESET);
    printf("\n%s                         [ 1 ] INICIAR JOGO%s\n", VERDE, RESET);
    printf("                         [ 2 ] COMO JOGAR\n");
    printf("                         [ 3 ] SOBRE O PROJETO\n");
    printf("                         [ 0 ] SAIR\n\n");
}

void tutorial(void) {
    limparTela(); moldura("MANUAL DO OPERADOR");
    printf("\n1. Receba ofertas de naves e decida se vale a pena desmontá-las.\n");
    printf("2. Inspecione as peças para conhecer raridade, conservação e valor.\n");
    printf("3. Recupere peças danificadas pagando o custo da operação.\n");
    printf("4. Venda peças para ganhar créditos e reputação.\n");
    printf("5. Eventos aleatórios podem trazer bônus ou prejuízos.\n\n");
    printf("Objetivo: alcance 5.000 créditos e reputação 10 para se tornar\n");
    printf("uma referência no mercado de sucata espacial.\n");
    pausar();
}

void sobre(void) {
    limparTela(); moldura("SOBRE O PROJETO");
    printf("\nFerro Velho intergalático é um simulador de administração de um ferro-velho\n");
    printf("espacial, desenvolvido em linguagem C.\n");
    printf("O projeto utiliza struct, vetor, matriz, funções, ponteiros,\n");
    printf("condicionais e estruturas de repetição.\n");
    pausar();
}

const char *textoRaridade(int raridade) {
    switch (raridade) {
        case 1: return "Comum";
        case 2: return "Incomum";
        case 3: return "Rara";
        default: return "Lendaria";
    }
}

// Ponteiro permite atualizar diretamente o nível do jogador.
void atualizarNivel(Jogador *jogador) {
    int novoNivel = 1 + jogador->reputacao / 3;
    if (novoNivel > 4) novoNivel = 4;
    jogador->nivel = novoNivel;
}

// Mostra o estado atual do jogador.
void mostrarStatus(Jogador *jogador) {
    printf("%sCRÉDITOS: %.2f | REPUTAÇÃO: %d | NÍVEL: %d%s\n",
    AMARELO, jogador->creditos, jogador->reputacao, jogador->nivel, RESET);
}

// Insere uma peça no vetor. a nova é recebida por valo
void adicionarPeca(Peca estoque[], int *quantidade, Peca nova) {
    if (*quantidade >= MAX_PECAS) return;
    estoque[*quantidade] = nova; // Copia a estrutura recebida por valor.
    (*quantidade)++; // Ponteiro: atualiza a quantidade na função que chamou.
}

// Recebe uma nave, cobra o custo e gera três componentes.
void receberNave(Peca estoque[], int *quantidade, Jogador *jogador) {
    const char *modelos[3] = {"Nave cargueira", "Nave militar", "Nave desconhecida"};
    const float custos[3] = {100.0f, 250.0f, 400.0f};
    const int riscos[3] = {1, 2, 3};
    // Matriz de peças: linha = modelo de nave; coluna = componente.
    const char *pecas[3][3] = {
        {"Motor auxiliar", "Compartimento de carga", "Painel de navegacao"},
        {"Motor de combate", "Sistema de comunicacao", "Nucleo energetico"},
        {"Artefato alienigena", "Reator instavel", "Modulo desconhecido"}
    };
    // Matriz de valores, alinhada às posições da matriz de peças.
    const float valores[3][3] = {
        {150, 180, 220}, {300, 200, 800}, {650, 500, 1000}
    };
    int modelo, i, raridade, conservacao, evento;
    Peca nova;

    limparTela(); moldura("CENTRAL DE RECEBIMENTO DE NAVES");
    mostrarStatus(jogador);
    if (*quantidade > MAX_PECAS - 3) {
        printf("\n%sEstoque sem espaco. Libere pelo menos 3 vagas antes de receber outra nave.%s\n", VERMELHO, RESET);
        pausar(); return;
    }
    modelo = rand() % 3;
    printf("\n%sNOVA TRANSMISSAO DETECTADA!%s\n", AMARELO, RESET);
    printf("Oferta: %s | Custo: %.2f creditos | Risco: %s\n", modelos[modelo], custos[modelo],
           riscos[modelo] == 1 ? "baixo" : (riscos[modelo] == 2 ? "medio" : "alto"));
    printf("\nPecas estimadas:\n");
    for (i = 0; i < 3; i++) printf(" - %s (valor potencial %.2f cr)\n", pecas[modelo][i], valores[modelo][i]);
    printf("\n[1] Aceitar oferta   [0] Recusar oferta\n");
    if (lerInteiro("Escolha: ", 0, 1) == 0) {
        printf("\nOferta recusada. Nenhum credito foi gasto.\n");
        pausar(); return;
    }
    if (jogador->creditos < custos[modelo]) {
        printf("\n%sCreditos insuficientes para aceitar esta oferta.%s\n", VERMELHO, RESET);
        pausar(); return;
    }
    jogador->creditos -= custos[modelo];
    for (i = 0; i < 3; i++) {
        strcpy(nova.nome, pecas[modelo][i]);
        raridade = (modelo == 2 && i == 0) ? 4 : (rand() % 3 + 1);
        conservacao = 35 + rand() % 61;
        nova.raridade = raridade;
        nova.conservacao = conservacao;
        nova.valor = valores[modelo][i] * (0.5f + conservacao / 200.0f) * (1.0f + (raridade - 1) * 0.15f);
        nova.recuperada = 0;
        adicionarPeca(estoque, quantidade, nova);
    }
    jogador->navesRecebidas++;
    jogador->ocorrencias++;
    printf("\n%sNave recebida! Tres componentes foram adicionados ao estoque.%s\n", VERDE, RESET);
    evento = rand() % 4;
    if (evento == 0) {
        jogador->creditos += 75;
        printf("%sEVENTO: voce encontrou um pequeno lote de creditos no painel da nave. +75 cr.%s\n", VERDE, RESET);
    } else if (evento == 1) {
        jogador->creditos -= 40;
        if (jogador->creditos < 0) jogador->creditos = 0;
        printf("%sALERTA: taxa emergencial de descontaminacao. -40 cr.%s\n", VERMELHO, RESET);
    } else if (evento == 2) {
        jogador->reputacao++;
        printf("%sEVENTO: a comunidade local elogiou sua operacao. +1 reputacao.%s\n", VERDE, RESET);
    } else {
        printf("%sEVENTO: operacao concluida sem imprevistos.%s\n", CINZA, RESET);
    }
    atualizarNivel(jogador);
    pausar();
}

// Exibe as características de cada peça armazenada
void inspecionarPecas(Peca estoque[], int quantidade) {
    int i;
    limparTela(); moldura("INSPECAO DE COMPONENTES");
    if (quantidade == 0) { printf("\nEstoque vazio. Receba uma nave primeiro.\n"); pausar(); return; }
    for (i = 0; i < quantidade; i++) {
        printf("\n[%d] %s\n", i + 1, estoque[i].nome);
        printf("    Raridade: %-9s Conservacao: %d%%  Valor estimado: %.2f cr\n",
               textoRaridade(estoque[i].raridade), estoque[i].conservacao, estoque[i].valor);
        printf("    Estado: %s\n", estoque[i].recuperada ? "Recuperada" : "Nao recuperada");
    }
    pausar();
}

// Recupera uma peca e altera créditos, conservação e valores
void recuperarPeca(Peca estoque[], int quantidade, Jogador *jogador) {
    int indice, custo, i;
    limparTela(); moldura("OFICINA DE RECUPERACAO");
    if (quantidade == 0) { printf("\nNao ha pecas para recuperar.\n"); pausar(); return; }
    for (i = 0; i < quantidade; i++)
        printf("%d - %-28s Conservacao: %d%% %s\n", i + 1, estoque[i].nome,
               estoque[i].conservacao, estoque[i].recuperada ? "[RECUPERADA]" : "");
    indice = lerInteiro("\nEscolha a peca (0 cancela): ", 0, quantidade) - 1;
    if (indice < 0) return;
    if (estoque[indice].recuperada || estoque[indice].conservacao >= 95) {
        printf("\nEsta peca nao precisa de recuperacao.\n"); pausar(); return;
    }
    custo = 40 + (100 - estoque[indice].conservacao) / 2;
    printf("Custo da recuperacao: %d creditos.\n", custo);
    if (jogador->creditos < custo) { printf("Creditos insuficientes.\n"); pausar(); return; }
    jogador->creditos -= custo;
    estoque[indice].conservacao += 30;
    if (estoque[indice].conservacao > 100) estoque[indice].conservacao = 100;
    estoque[indice].valor *= 1.25f;
    estoque[indice].recuperada = 1;
    jogador->ocorrencias++;
    if (rand() % 5 == 0) {
        jogador->creditos += 25;
        printf("%sBONUS: material excedente foi reaproveitado. +25 cr.%s\n", VERDE, RESET);
    }
    printf("\n%sPeca recuperada com sucesso! Novo valor: %.2f cr.%s\n", VERDE, estoque[indice].valor, RESET);
    pausar();
}

// Vende peças e remove o item vendido
void negociar(Peca estoque[], int *quantidade, Jogador *jogador) {
    int indice, confirmacao, i;
    float oferta;
    int continuar = 1;

    while (continuar) {
        limparTela();
        moldura("MERCADO INTERGALÁCTICO");
        mostrarStatus(jogador);

        if (*quantidade == 0) {
            printf("\nNao ha pecas disponiveis para venda.\n");
            pausar();
            return;
        }

        printf("\nPECAS DISPONIVEIS PARA VENDA:\n");
        for (i = 0; i < *quantidade; i++) {
            printf("%2d - %-28s | %.2f cr | %s\n",
                   i + 1, estoque[i].nome, estoque[i].valor,
                   estoque[i].recuperada ? "Recuperada" : "Sem recuperacao");
        }

        printf("\nDigite 0 para voltar ao menu principal.\n");
        indice = lerInteiro("Escolha uma peca para negociar: ", 0, *quantidade) - 1;

        if (indice < 0) {
            continuar = 0;
        } else {
            oferta = estoque[indice].valor * (0.75f + (rand() % 41) / 100.0f);
            printf("\nComprador oferece %.2f creditos pela peca %s.\n",
                   oferta, estoque[indice].nome);
            confirmacao = lerInteiro("Aceitar a oferta? [1] Sim [0] Nao: ", 0, 1);

            if (confirmacao) {
                jogador->creditos += oferta;
                jogador->reputacao++;
                jogador->pecasVendidas++;

                for (i = indice; i < *quantidade - 1; i++) {
                    estoque[i] = estoque[i + 1];
                }
                (*quantidade)--;

                atualizarNivel(jogador);
                printf("\nVenda realizada! +%.2f creditos e +1 reputacao.\n",
                       oferta);

                if (*quantidade == 0) {
                    printf("\nVoce vendeu todas as pecas do estoque.\n");
                    continuar = 0;
                } else {
                    printf("\nA lista sera atualizada. Voce pode negociar outra peca.\n");
                }
            } else {
                printf("\nOferta recusada. A peca continua no estoque.\n");
                printf("Voce pode escolher outra peca ou digitar 0 para sair.\n");
            }

            if (continuar) {
                printf("\nPressione ENTER para continuar...");
                {
                    char linha[8];
                    fgets(linha, sizeof(linha), stdin);
                }
            }
        }
    }

    pausar();
}

// Mostra a quantidade e a lista de peças guardadas.
void consultarEstoque(Peca estoque[], int quantidade) {
    int i;
    limparTela(); moldura("INVENTARIO");
    printf("\nPecas armazenadas: %d/%d\n", quantidade, MAX_PECAS);
    if (quantidade > 0) {
        printf("\nCOMPONENTES NO ESTOQUE:\n");
        for (i = 0; i < quantidade; i++)
            printf("%2d. %-28s | Valor: %.2f cr\n", i + 1, estoque[i].nome, estoque[i].valor);
    }
    pausar();
}

// Apresenta os resultados acumulados da partida.
void relatorio(const Jogador *jogador, int quantidade) {
    limparTela(); moldura("RELATORIO DE DESEMPENHO");
    printf("\n  Creditos disponiveis : %.2f\n", jogador->creditos);
    printf("  Reputacao            : %d\n", jogador->reputacao);
    printf("  Nivel operacional    : %d/4\n", jogador->nivel);
    printf("  Naves recebidas      : %d\n", jogador->navesRecebidas);
    printf("  Pecas vendidas       : %d\n", jogador->pecasVendidas);
    printf("  Pecas no estoque     : %d/%d\n", quantidade, MAX_PECAS);
    printf("  Operacoes realizadas : %d\n", jogador->ocorrencias);
    if (jogador->creditos >= 5000 && jogador->reputacao >= 10)
        printf("\n%sRANK MAXIMO ALCANCADO! Voce e uma lenda do ferro-velho espacial!%s\n", AMARELO, RESET);
    pausar();
}

// Controla o menu de operações durante o jogo.
void jogar(void) {
    // Vetor com capacidade para armazenar até 15
    Peca estoque[MAX_PECAS];
    int opcao, quantidade = 0;
    Jogador jogador = {500.0f, 0, 1, 0, 0, 0};
    do {
        limparTela(); cabecalho();
        mostrarStatus(&jogador);
        printf("\n%s+------------------------ CENTRAL DE OPERACOES ----------------------+%s\n", LARANJA, RESET);
        printf("|1 - Receber nave                                                    |\n");
        printf("|2 - Inspecionar peças                                               |\n");
        printf("|3 - Recuperar materiais                                             |\n");
        printf("|4 - Negociar com compradores                                        |\n");
        printf("|5 - Consultar estoque                                               |\n");
        printf("|6 - Relatorio do ferro-velho                                        |\n");
        printf("|0 - Encerrar expediente                                             |\n");
        printf("%s+--------------------------------------------------------------------+%s\n", LARANJA, RESET);
        opcao = lerInteiro("\nSelecione uma operacao: ", 0, 6);
        switch (opcao) {
            case 1: receberNave(estoque, &quantidade, &jogador); break;
            case 2: inspecionarPecas(estoque, quantidade); break;
            case 3: recuperarPeca(estoque, quantidade, &jogador); break;
            case 4: negociar(estoque, &quantidade, &jogador); break;
            case 5: consultarEstoque(estoque, quantidade); break;
            case 6: relatorio(&jogador, quantidade); break;
            case 0: break;
        }
    } while (opcao != 0);
    limparTela(); moldura("EXPEDIENTE ENCERRADO");
    printf("Saldo final: %.2f creditos | Reputacao: %d | Pecas vendidas: %d\n",
           jogador.creditos, jogador.reputacao, jogador.pecasVendidas);
    if (jogador.creditos >= 5000 && jogador.reputacao >= 10)
        printf("%sPARABÉNS! Você conquistou o titulo de Lenda Intergaláctica!%s\n", AMARELO, RESET);
    else
        printf("Continue expandindo seu negócio nas próximas operações!\n");
    pausar();
}

// Inicializa o sorteio e apresenta o menu inicial por função
int main(void) {
    int opcao;
    srand((unsigned int)time(NULL));
    do {
        telaInicial();
        opcao = lerInteiro("Selecione uma opção: ", 0, 3);
        switch (opcao) {
            case 0: printf("\nAté a próxima!\n"); break;
            case 1: jogar(); break;
            case 2: tutorial(); break;
            case 3: sobre(); break;
        }
    } while (opcao != 0);
    return 0;
}