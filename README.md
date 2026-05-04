# Rato no Labirinto - Backtracking (Disciplina de IA)

Projeto C++17 que implementa a tecnica de **Backtracking** (busca em
profundidade com retrocesso, conforme **Aula 3 revisada.pptx**, slide 9)
aplicada ao problema classico do **Rato no Labirinto**, atendendo aos
requisitos da atividade documentada em `atividade_backtracking_documentada.docx`.

## Estrutura do projeto

```
maze_backtracking/
├── CMakeLists.txt
├── README.md
├── include/
│   ├── Position.hpp
│   ├── Maze.hpp
│   ├── Solution.hpp
│   ├── IMazeSolver.hpp
│   └── BacktrackingMazeSolver.hpp
├── src/
│   ├── main.cpp
│   ├── Maze.cpp
│   ├── Solution.cpp
│   └── BacktrackingMazeSolver.cpp
├── examples/
│   ├── maze_4x4.txt
│   ├── maze_5x5.txt
│   ├── maze_6x6.txt
│   └── maze_unsolvable.txt
└── docs/
    └── Documentacao_Labirinto_Backtracking.docx
```

## Compilacao

### Com CMake (recomendado)

```bash
cd maze_backtracking
cmake -S . -B build
cmake --build build --config Release
```

O executavel sera gerado em `build/maze_backtracking` (Linux/Mac) ou
`build/Release/maze_backtracking.exe` (Windows).

### Direto com g++ (alternativa rapida)

```bash
g++ -std=c++17 -O2 -Wall -Wextra -Iinclude \
    src/main.cpp src/Maze.cpp src/Solution.cpp src/BacktrackingMazeSolver.cpp \
    -o maze_backtracking
```

## Execucao

```
maze_backtracking <arquivo_de_entrada> [opcoes]

Opcoes:
  -d, --directions <2|4|8>   Numero de direcoes de movimento (default: 4)
  -a, --all                  Procurar todas as solucoes possiveis
  -h, --help                 Mostra a ajuda
```

### Exemplos

Encontrar uma solucao em um labirinto 5x5 com 4 direcoes:

```bash
./maze_backtracking examples/maze_5x5.txt
```

Listar todas as solucoes possiveis:

```bash
./maze_backtracking examples/maze_4x4.txt --all
```

Restringir a apenas 2 movimentos (baixo, direita) - formulacao tradicional:

```bash
./maze_backtracking examples/maze_4x4.txt -d 2
```

## Formato do arquivo de entrada

Texto simples separado por espaco/quebra de linha:

```
<linhas> <colunas>
<linha 0>
<linha 1>
...
```

Cada celula contem `1` (livre) ou `0` (parede). A entrada e sempre `(0,0)`
e o objetivo e `(linhas-1, colunas-1)`.

Exemplo (`examples/maze_4x4.txt`):

```
4 4
1 0 0 0
1 1 0 1
0 1 0 0
1 1 1 1
```

## Codigos de retorno

| Codigo | Significado                                |
|--------|--------------------------------------------|
| 0      | Sucesso (pelo menos uma solucao encontrada) |
| 1      | Erro generico de uso ou execucao            |
| 2      | Nenhum caminho encontrado                   |
| 3      | Erro ao ler/validar o arquivo de entrada    |

## Algoritmo

A funcao recursiva `BacktrackingMazeSolver::backtrack` implementa os tres
momentos canonicos da estrategia de retrocesso (slides 9-14 da Aula 3):

1. **Avanco** - escolhe uma direcao, marca a celula candidata e empilha-a.
2. **Verificacao** - se a celula candidata e o objetivo, registra a solucao.
3. **Retrocesso** - desfaz a marcacao e desempilha quando o ramo se esgota.

O documento `docs/Documentacao_Labirinto_Backtracking.docx` traz a analise
completa em portugues, incluindo descricao das estruturas de dados, exemplo
de entrada/saida e referencias.

## Referencia consultada

GeeksforGeeks. *Rat in a Maze | Backtracking-2*. Disponivel em
`https://www.geeksforgeeks.org/rat-in-a-maze-backtracking-2/`. Adaptacao
para C++17 com classes, RAII, interface abstrata e CLI configuravel.
