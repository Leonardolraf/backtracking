// Position.hpp - Tipo basico de coordenada (linha, coluna).
// Usado em todo o projeto para representar tanto posicoes no tabuleiro
// quanto deslocamentos de movimento (ex.: {1,0} = "ir uma linha para baixo").
#pragma once

#include <cstddef>
#include <functional>

namespace maze {

// Par (linha, coluna) com semantica de vetor: somar duas Positions tem o
// efeito de aplicar um deslocamento. Membros publicos por se tratar de
// um Plain Data Object - encapsulamento extra seria sobre-engenharia.
struct Position {
    int row{0};
    int col{0};

    constexpr Position() = default;
    constexpr Position(int r, int c) : row{r}, col{c} {}

    // Soma vetorial usada pelo solver: posicao + deslocamento = nova posicao.
    constexpr Position operator+(const Position& other) const noexcept {
        return Position{row + other.row, col + other.col};
    }

    // Igualdade: dois Positions sao iguais quando linha e coluna coincidem.
    constexpr bool operator==(const Position& other) const noexcept {
        return row == other.row && col == other.col;
    }

    constexpr bool operator!=(const Position& other) const noexcept {
        return !(*this == other);
    }
};

} // namespace maze

// Especializacao de std::hash<Position> para permitir uso em containers
// associativos (std::unordered_set/_map). Nao e usado pelo Backtracking
// atual, mas mantido para extensoes futuras (ex.: BFS com lista fechados
// explicita, conforme Aula 3).
namespace std {
template <>
struct hash<maze::Position> {
    std::size_t operator()(const maze::Position& p) const noexcept {
        return (static_cast<std::size_t>(p.row) << 16) ^ static_cast<std::size_t>(p.col);
    }
};
} // namespace std
