// BacktrackingMazeSolver.hpp - Implementacao concreta da interface IMazeSolver.
// Aplica a tecnica de Backtracking (busca em profundidade com retrocesso),
// conforme apresentada na Aula 3 revisada (slide 9).
#pragma once

#include "IMazeSolver.hpp"
#include "Position.hpp"

#include <vector>

namespace maze {

// Conjunto de direcoes de movimento permitidas. Configurado pelo usuario
// na linha de comando atraves da opcao -d / --directions.
enum class DirectionSet : int {
    kTwo   = 2, // baixo, direita (formulacao tradicional minima)
    kFour  = 4, // 4-conectividade: cima, baixo, esquerda, direita
    kEight = 8  // 4-conectividade + 4 diagonais
};

// Resolve o labirinto pela tecnica de Backtracking. A classe e final
// (nao pode ser estendida) por opcao de design - extensoes da estrategia
// devem implementar IMazeSolver diretamente, em vez de herdar daqui.
class BacktrackingMazeSolver final : public IMazeSolver {
public:
    // Constroi o solver e ja prepara o vetor de direcoes conforme a opcao.
    explicit BacktrackingMazeSolver(DirectionSet ds = DirectionSet::kFour);

    // Encontra a primeira solucao (ou std::nullopt se nao houver).
    std::optional<Solution> solve(const Maze& maze) override;

    // Enumera todas as solucoes possiveis.
    std::vector<Solution> solveAll(const Maze& maze) override;

private:
    // Vetor de deslocamentos (linha, coluna) tentados em cada nivel da
    // recursao. A ORDEM dos elementos define o formato da arvore de busca.
    std::vector<Position> directions_;

    // Nucleo recursivo do Backtracking. Recebe a posicao corrente, a solucao
    // parcial em construcao (mutavel) e o reservatorio de resultados.
    // Retorna true apenas em modo "primeira solucao" para abortar a recursao
    // assim que um caminho e encontrado.
    bool backtrack(const Maze& maze,
                   const Position& current,
                   Solution& solution,
                   bool stopAtFirst,
                   std::vector<Solution>& results) const;

    // Preenche directions_ a partir do enum DirectionSet.
    void initDirections(DirectionSet ds);
};

} // namespace maze
