# Function Calculator

Calculadora de expressões aritméticas em C++, executada no terminal. Interpreta entradas e calcula o resultado respeitando a precedência das operações.

O projeto está em desenvolvimento. A versão atual trabalha com operações simples.

## Funcionalidades atuais

- Soma (`+`), subtração (`-`), multiplicação (`*`) e divisão (`/`).
- Parênteses, inclusive aninhados.
- Sinais unários: `-3`, `+3`, `3*-2` e `-(3+2)`.
- Números inteiros e decimais, usando ponto como separador: `12`, `1.5`, `.5` e `5.`.
- Espaços e tabulações entre os elementos da expressão.
- Detecção de números malformados, caracteres inválidos, erros de sintaxe e divisão por zero.
- Testes de regressão com relatório em arquivo TXT.

## Como funciona

O processamento acontece em três etapas:

1. **Entrada:** `main.cpp` lê uma expressão por linha.
2. **Análise léxica:** `tokenizer`, em `lexer.cpp`, transforma o texto em tokens de números, operadores e parênteses, acrescentando um token `END` ao final.
3. **Avaliação:** `Calculator` percorre os tokens usando um parser descendente recursivo e retorna um resultado do tipo `double`.

O parser divide a avaliação em níveis:

| Método | Responsabilidade |
| --- | --- |
| `expression()` | Soma e subtração |
| `term()` | Multiplicação e divisão |
| `factor()` | Números, sinais unários e expressões entre parênteses |

Multiplicação e divisão têm prioridade sobre soma e subtração. Operações do mesmo nível são avaliadas da esquerda para a direita: `8/4/2` equivale a `(8/4)/2`, resultando em `1`. Parênteses permitem alterar a ordem.

Antes da avaliação, `calculate()` verifica se o vetor não está vazio e se contém um único `END`, na última posição. O acesso aos tokens usa `std::vector::at`, que verifica os limites.

## Estrutura do projeto

```text
function_calculator/
├── main.cpp               # Interface de terminal
├── lexer.h                # Tipos de token e declaração de tokenizer
├── lexer.cpp              # Leitura e validação dos elementos da expressão
├── calculator.h           # Declaração da classe Calculator
├── calculator.cpp         # Implementação do parser e dos cálculos
├── test_calculator.cpp    # Testes de regressão
└── README.md
```

Os executáveis e `test_results.txt` são arquivos gerados pela compilação e pela execução dos testes.

## Requisitos

- Compilador C++ com suporte a C++17, como o GCC (`g++`).
- Terminal para compilar e executar os programas.

Não há dependências externas à biblioteca padrão do C++. No Windows, os comandos abaixo podem ser executados no PowerShell com `g++` disponível no `PATH`.

## Compilar e executar

Abra o terminal na pasta do projeto.

### Windows — PowerShell

```powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp lexer.cpp calculator.cpp -o calculator.exe
.\calculator.exe
```

### Linux e macOS — com g++ disponível

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp lexer.cpp calculator.cpp -o calculator
./calculator
```

Digite uma expressão e pressione Enter. O programa continua recebendo expressões até você digitar exatamente `exit` ou encerrar a entrada. Linhas completamente vazias são ignoradas. Após um erro, é possível digitar outra expressão normalmente.

Compile a calculadora e os testes separadamente: ambos possuem uma função `main()`, portanto não devem ser ligados no mesmo executável.

## Exemplos de entrada e saída

Ao iniciar:

```text
******************** CALCULATOR ********************
Enter an expression (or 'exit'):
```

Exemplos de expressões e respectivas linhas de resultado:

| Entrada | Saída |
| --- | --- |
| `3+5*2` | `3+5*2=13` |
| `(3+5)*2` | `(3+5)*2=16` |
| `2*(3+(4*5))` | `2*(3+(4*5))=46` |
| `-3+5` | `-3+5=2` |
| `3*-2` | `3*-2=-6` |
| `3--2` | `3--2=5` |
| `.5+5.` | `.5+5.=5.5` |
| `8/4/2` | `8/4/2=1` |

Exemplos de erros:

| Entrada | Saída |
| --- | --- |
| `1/0` | `Error: Division by zero.` |
| `1.2.3+4` | `Error: Invalid number: multiple decimal points.` |
| `(3+5` | `Error: Closing parenthesis required ')'.` |
| `2 3` | `Error: Unprocessed text remained at the end.` |
| `3@2` | `Error: Invalid character: @` |

## Executar os testes

Os testes verificam a interface de `calculate()` e o fluxo completo de texto para tokens e resultado. Incluem precedência, parênteses, sinais unários, decimais, entradas inválidas e reutilização da calculadora após erros. Comparações de resultados decimais usam tolerância para ponto flutuante.

### Windows — PowerShell

```powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic test_calculator.cpp calculator.cpp lexer.cpp -o test_calculator.exe
.\test_calculator.exe
```

### Linux e macOS — com g++ disponível

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic test_calculator.cpp calculator.cpp lexer.cpp -o test_calculator
./test_calculator
```

Quando todos os testes passam, o terminal mostra:

```text
All tests passed. Report: test_results.txt
```

Se houver uma falha, o resumo terá este formato, com a quantidade correspondente:

```text
1 Test(s) failed. Check test_results.txt for details.
```

O arquivo `test_results.txt` é criado no diretório de execução e substituído a cada rodada. Ele contém os resultados individuais e a quantidade final de falhas. Exemplo de trechos do relatório:

```text
OK: Empty vector -> Token list cannot be empty.
OK: 3+5*2 = 13
OK: (3+5)*2 = 16
OK: rejected [1/0] -> Division by zero.
Failures: 0
```

O executável de testes retorna código `0` quando todos passam e `1` quando há falhas ou problemas ao abrir ou salvar o relatório.

## Limitações e próximos passos

- Potenciação (`^`), variáveis e atribuições ainda não são suportadas.
- Notação científica, como `1e3`, ainda não é reconhecida.
- Multiplicação deve ser explícita: use `2*(3+4)` em vez de `2(3+4)`.
- O separador decimal é o ponto; vírgulas não são aceitas.
- Os cálculos usam `double`, sujeito à precisão finita de ponto flutuante. A saída usa a formatação padrão de `std::cout` e pode arredondar os valores exibidos.

As próximas etapas previstas são implementar potenciação com precedência e associatividade definidas, depois permitir expressões com variáveis, ampliando os testes a cada funcionalidade.
