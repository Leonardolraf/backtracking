// Solution.hpp - Declaracao da estrutura que representa o caminho corrente.
// Conceitualmente e a "lista fechados" da Aula 3 (slide 12), mas restrita
// ao caminho em construcao na tentativa atual da busca em profundidade.
#pragma once

#include "Position.hpp"

#include <ostream>
#include <vector>

namespace maze {

// Solution mantem duas vistas sincronizadas do mesmo estado parcial:
//   - matrix_: matriz 0/1 do tamanho do tabuleiro - permite O(1) verificar
//              se uma celula ja foi visitada no caminho corrente;
//   - path_:   sequencia ordenada das posicoes em ordem de visita - usada
//              para imprimir o caminho passo-a-passo na saida final.
//
// As operacoes mark/pushStep e unmark/popStep representam exatamente o
// AVANCO e o RETROCESSO do algoritmo de Backtracking.
class Solution {
public:
    // Cria uma Solution vazia com matriz toda zerada e caminho vazio.
    Solution(int rows, int cols);

    int rows() const noexcept { return rows_; }
    int cols() const noexcept { return cols_; }

    // Marca a celula como parte do caminho corrente (passo de avanco).
    void mark(const Position& p);

    // Desmarca a celula (passo de retrocesso do Backtracking).
    void unmark(const Position& p);

    // Retorna true se a celula ja faz parte do caminho corrente.
    bool isMarked(const Position& p) const;

    // Anexa/remove a posicao no vetor ordenado do caminho. Sao chamados em
    // par com mark/unmark para manter as duas vistas sincronizadas.
    void pushStep(const Position& p) { path_.push_back(p); }
    void popStep() { if (!path_.empty()) path_.pop_back(); }

    // Acessores somente-leitura para impressao/debug.
    const std::vector<Position>& path() const noexcept { return path_; }
    const std::vector<std::vector<int>>& matrix() const noexcept { return matrix_; }

    // Imprime a matriz de marcacao seguida da sequencia de posicoes do caminho.
    void print(std::ostream& os) const;

private:
    int rows_;
    int cols_;
    std::vector<std::vector<int>> matrix_; // marcacao 0/1 do caminho corrente
    std::vector<Position> path_;           // sequencia ordenada de visitas
};

} // namespace maze
