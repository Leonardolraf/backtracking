// BacktrackingMazeSolver.cpp - Resolve o labirinto pela tecnica de Backtracking.
// E o coracao do projeto: implementa busca em profundidade com retrocesso,
// exatamente conforme apresentado na Aula 3 (slide 9). Trabalha sobre um
// objeto Maze imutavel e constroi uma Solution incremental que e desfeita
// quando uma tentativa nao leva ao objetivo.
#include "BacktrackingMazeSolver.hpp"

namespace maze {

// Construtor: monta o vetor de direcoes ja no ato da criacao, conforme o
// modo escolhido pelo usuario na linha de comando (2, 4 ou 8 movimentos).
BacktrackingMazeSolver::BacktrackingMazeSolver(DirectionSet ds) {
    initDirections(ds);
}

// Preenche directions_ com os deslocamentos (linha, coluna) que serao
// tentados em cada chamada recursiva. A ORDEM importa: ela determina a
// forma da arvore de busca. Manter "baixo" e "direita" no inicio reproduz
// a versao classica do problema na literatura.
void BacktrackingMazeSolver::initDirections(DirectionSet ds) {
    directions_.clear();
    directions_.push_back({ 1,  0}); // baixo
    directions_.push_back({ 0,  1}); // direita
    if (ds == DirectionSet::kFour || ds == DirectionSet::kEight) {
        directions_.push_back({-1,  0}); // cima
        directions_.push_back({ 0, -1}); // esquerda
    }
    if (ds == DirectionSet::kEight) {
        directions_.push_back({ 1,  1});
        directions_.push_back({ 1, -1});
        directions_.push_back({-1,  1});
        directions_.push_back({-1, -1});
    }
}

// API publica para "encontre UM caminho". Trata o caso degenerado da entrada
// bloqueada, prepara a Solution inicial marcando a celula de partida e
// dispara a recursao em modo "stopAtFirst" para abortar assim que achar
// uma solucao. Retorna std::nullopt quando o espaco de estados esgota
// sem que o objetivo seja alcancado.
std::optional<Solution> BacktrackingMazeSolver::solve(const Maze& maze) {
    if (!maze.isOpen(maze.start())) return std::nullopt;

    Solution sol{maze.rows(), maze.cols()};
    std::vector<Solution> sink;

    sol.mark(maze.start());
    sol.pushStep(maze.start());

    if (backtrack(maze, maze.start(), sol, /*stopAtFirst=*/true, sink)) {
        return sol;
    }
    return std::nullopt;
}

// API publica para "enumere TODAS as solucoes". E util para visualizar a
// arvore de busca completa, mas pode ser caro em tabuleiros grandes (custo
// potencialmente exponencial). Reusa o mesmo nucleo recursivo, mudando
// apenas a flag stopAtFirst para false.
std::vector<Solution> BacktrackingMazeSolver::solveAll(const Maze& maze) {
    std::vector<Solution> results;
    if (!maze.isOpen(maze.start())) return results;

    Solution sol{maze.rows(), maze.cols()};
    sol.mark(maze.start());
    sol.pushStep(maze.start());

    backtrack(maze, maze.start(), sol, /*stopAtFirst=*/false, results);
    return results;
}

// Nucleo recursivo do Backtracking. Em cada chamada, "current" representa
// a celula atualmente sob exame; "solution" e a solucao parcial em
// construcao (mutavel: avancos e retrocessos a modificam in-loco). A
// pilha de chamadas faz o papel da "lista abertos" da Aula 3, e a matriz
// de marcacao da Solution faz o papel da "lista fechados".
//
// Os 4 momentos canonicos da estrategia estao numerados abaixo, conforme
// exigido por atividade_backtracking_documentada.docx.
bool BacktrackingMazeSolver::backtrack(const Maze& maze,
                                       const Position& current,
                                       Solution& solution,
                                       bool stopAtFirst,
                                       std::vector<Solution>& results) const {
    // (1) Condicao de parada da recursao: chegamos ao objetivo.
    if (current == maze.goal()) {
        results.push_back(solution);
        return stopAtFirst;
    }

    for (const Position& delta : directions_) {
        const Position next = current + delta;

        // (2) Criterio de validade da escolha parcial.
        if (maze.isOpen(next) && !solution.isMarked(next)) {
            // (3) Avanco para nova tentativa.
            solution.mark(next);
            solution.pushStep(next);

            if (backtrack(maze, next, solution, stopAtFirst, results)) {
                return true;
            }

            // (4) Retrocesso: desfaz a escolha inadequada.
            solution.unmark(next);
            solution.popStep();
        }
    }
    return false;
}

} // namespace maze
