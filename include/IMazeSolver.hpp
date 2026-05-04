// IMazeSolver.hpp - Interface abstrata para qualquer estrategia de resolucao.
// Aplica o Dependency Inversion Principle (D do SOLID): o main depende
// desta abstracao em vez da classe concreta BacktrackingMazeSolver, o que
// permite trocar a estrategia (BFS, A*, Hill Climbing - todas descritas
// em "Aula 3 revisada.pptx") sem alterar o codigo de chamada.
#pragma once

#include "Maze.hpp"
#include "Solution.hpp"

#include <optional>
#include <vector>

namespace maze {

class IMazeSolver {
public:
    virtual ~IMazeSolver() = default;

    // Tenta encontrar UMA solucao. Retorna std::nullopt se nao houver caminho
    // entre a entrada e o objetivo.
    virtual std::optional<Solution> solve(const Maze& maze) = 0;

    // Enumera TODAS as solucoes possiveis. Retorna vetor vazio quando nao
    // existem caminhos. Custo potencialmente exponencial.
    virtual std::vector<Solution> solveAll(const Maze& maze) = 0;
};

} // namespace maze
