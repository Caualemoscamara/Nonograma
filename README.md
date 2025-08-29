# Projeto Nonogram em C

Este projeto implementa o jogo **Nonogram (Picross)** em linguagem C.  
O jogo consiste em resolver um quebra-cabeça lógico, preenchendo uma grade de acordo com as pistas fornecidas.

---

## 📂 Estrutura do Projeto

- **main.c**  
  Arquivo principal do programa.  
  Responsável por inicializar o jogo, chamar as funções necessárias e controlar o fluxo principal da aplicação.

- **nonogram.c**  
  Implementação das funções relacionadas à lógica do Nonogram.  
  Aqui estão as operações que manipulam a matriz, validam jogadas e checam se o jogador venceu.

- **nonogram.h**  
  Arquivo de cabeçalho.  
  Contém as definições de funções, estruturas e constantes usadas por `main.c` e `nonogram.c`.

- **Makefile**  
  Arquivo de automação que permite compilar e executar o projeto de forma simplificada.

---

## ⚙️ Compilação e Execução

### 🔹 Compilando manualmente com `gcc`

Se preferir compilar sem usar o `Makefile`, execute o comando abaixo no terminal dentro da pasta do projeto:

```bash
gcc main.c nonogram.c -o nonogram
