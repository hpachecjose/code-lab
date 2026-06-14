// ============================================================
//  Desafio: Sistema de Avaliação por Matriz de Entidades
//  Compile: g++ -std=c++17 -o simulacao matriz_entidades.cpp
// ============================================================

#include <iostream>
#include <vector>
#include <random>
#include <iomanip>
#include <string>

// ============================================================
//  ENUM e STRUCT — Entidade
// ============================================================

enum class TipoEntidade {
    ALPHA,
    BETA,
    GAMMA
};

std::string tipoParaString(TipoEntidade t) {
    switch (t) {
        case TipoEntidade::ALPHA: return "ALPHA";
        case TipoEntidade::BETA:  return "BETA ";
        case TipoEntidade::GAMMA: return "GAMMA";
    }
    return "?????";
}

struct Entity {
    int           id;
    float         valor;
    TipoEntidade  tipo;
    bool          ativo;
};

// ============================================================
//  GERADOR DE ENTIDADES
// ============================================================

// Motor de aleatoriedade reutilizável em todo o programa
static std::mt19937 rng{ std::random_device{}() };

Entity gerarEntidade(int id) {
    std::uniform_real_distribution<float> distValor(0.0f, 100.0f);
    std::uniform_int_distribution<int>    distTipo(0, 2);
    std::uniform_int_distribution<int>    distBool(0, 1);

    Entity e;
    e.id    = id;
    e.valor = distValor(rng);
    e.tipo  = static_cast<TipoEntidade>(distTipo(rng));
    e.ativo = static_cast<bool>(distBool(rng));
    return e;
}

std::vector<Entity> gerarEntidades(int quantidade) {
    std::vector<Entity> entidades;
    entidades.reserve(quantidade);
    for (int i = 0; i < quantidade; ++i)
        entidades.push_back(gerarEntidade(i + 1));
    return entidades;
}

// ============================================================
//  CLASSE MATRIZ
// ============================================================

class Matriz {
public:
    Matriz(int linhas, int colunas)
        : linhas_(linhas), colunas_(colunas),
          grid_(linhas, std::vector<Entity>(colunas)) {}

    // Distribui o vetor de entidades pelo grid em ordem de leitura
    void preencher(const std::vector<Entity>& entidades) {
        int idx = 0;
        for (int l = 0; l < linhas_ && idx < (int)entidades.size(); ++l)
            for (int c = 0; c < colunas_ && idx < (int)entidades.size(); ++c)
                grid_[l][c] = entidades[idx++];
    }

    // Acesso direto a uma célula
    Entity& celula(int l, int c)             { return grid_[l][c]; }
    const Entity& celula(int l, int c) const { return grid_[l][c]; }

    int linhas()  const { return linhas_;  }
    int colunas() const { return colunas_; }

    // Imprime o grid formatado no terminal
    void imprimir(const std::string& titulo = "") const {
        const int larguraCelula = 28;
        const std::string separador(colunas_ * larguraCelula + colunas_ + 1, '-');

        if (!titulo.empty())
            std::cout << "\n=== " << titulo << " ===\n";

        std::cout << separador << "\n";
        for (int l = 0; l < linhas_; ++l) {
            std::cout << "|";
            for (int c = 0; c < colunas_; ++c) {
                const Entity& e = grid_[l][c];
                std::string celStr = " #" + std::to_string(e.id)
                    + " " + tipoParaString(e.tipo)
                    + " " + std::to_string((int)e.valor).substr(0, 3)
                    + (e.ativo ? " [ON] " : " [--] ");
                // Padding para alinhar
                while ((int)celStr.size() < larguraCelula)
                    celStr += ' ';
                std::cout << celStr << "|";
            }
            std::cout << "\n" << separador << "\n";
        }
    }

private:
    int linhas_;
    int colunas_;
    std::vector<std::vector<Entity>> grid_;
};

// ============================================================
//  AVALIADOR
// ============================================================

// Retorna true se a entidade satisfaz a condição de "crítica"
bool ehCritica(const Entity& e) {
    bool valorAlto  = e.valor > 70.0f;
    bool tipoValido = (e.tipo == TipoEntidade::ALPHA ||
                       e.tipo == TipoEntidade::BETA);
    return valorAlto && tipoValido && e.ativo;
}

// Verifica se pelo menos um vizinho (cima/baixo/esq/dir) está ativo
bool temVizinhoAtivo(const Matriz& m, int lin, int col) {
    const int dl[] = {-1, 1,  0, 0};
    const int dc[] = { 0, 0, -1, 1};
    for (int d = 0; d < 4; ++d) {
        int nl = lin + dl[d];
        int nc = col + dc[d];
        if (nl >= 0 && nl < m.linhas() && nc >= 0 && nc < m.colunas())
            if (m.celula(nl, nc).ativo)
                return true;
    }
    return false;
}

// Executa uma rodada de avaliação, retorna o número de entidades desativadas
int avaliar(Matriz& m) {
    // Primeiro identificamos quais serão desativadas (sem alterar durante a varredura)
    std::vector<std::pair<int,int>> paraDesativar;

    for (int l = 0; l < m.linhas(); ++l) {
        for (int c = 0; c < m.colunas(); ++c) {
            const Entity& e = m.celula(l, c);
            if (ehCritica(e) && temVizinhoAtivo(m, l, c))
                paraDesativar.push_back({l, c});
        }
    }

    // Agora aplicamos as mudanças
    for (auto& [l, c] : paraDesativar)
        m.celula(l, c).ativo = false;

    return static_cast<int>(paraDesativar.size());
}

// ============================================================
//  DESAFIO EXTRA — simulação com múltiplas rodadas
// ============================================================

void executarSimulacao(Matriz& m, int maxRodadas = 10) {
    std::uniform_real_distribution<float> chance(0.0f, 1.0f);

    std::cout << "\n---- Iniciando simulação com até "
              << maxRodadas << " rodadas ----\n";

    for (int rodada = 1; rodada <= maxRodadas; ++rodada) {
        int desativadas = avaliar(m);

        std::cout << "Rodada " << std::setw(2) << rodada
                  << ": " << desativadas << " entidade(s) desativada(s).\n";

        if (desativadas == 0) {
            std::cout << "Nenhuma entidade critica encontrada. Simulacao encerrada.\n";
            break;
        }

        // Reativação aleatória: 20% de chance por entidade desativada
        int reativadas = 0;
        for (int l = 0; l < m.linhas(); ++l) {
            for (int c = 0; c < m.colunas(); ++c) {
                Entity& e = m.celula(l, c);
                if (!e.ativo && chance(rng) < 0.20f) {
                    e.ativo = true;
                    ++reativadas;
                }
            }
        }
        if (reativadas > 0)
            std::cout << "         " << reativadas
                      << " entidade(s) reativada(s) aleatoriamente.\n";

        if (rodada == maxRodadas)
            std::cout << "Limite de rodadas atingido.\n";
    }
}

// ============================================================
//  MAIN
// ============================================================

int main() {
    constexpr int LINHAS  = 4;
    constexpr int COLUNAS = 5;
    constexpr int TOTAL   = LINHAS * COLUNAS;

    // 1. Gerar entidades aleatórias
    std::vector<Entity> entidades = gerarEntidades(TOTAL);

    // 2. Criar e preencher a matriz
    Matriz m(LINHAS, COLUNAS);
    m.preencher(entidades);

    // 3. Exibir estado inicial
    m.imprimir("Estado inicial");

    // 4. Executar simulação com múltiplas rodadas (desafio extra incluído)
    executarSimulacao(m, 10);

    // 5. Exibir estado final
    m.imprimir("Estado final");

    return 0;
}