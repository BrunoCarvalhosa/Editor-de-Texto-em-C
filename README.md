# 📝 Editor de Texto em C

Este projeto é a implementação de um editor de texto simples em linguagem C, desenvolvido como trabalho acadêmico no 2º semestre do curso de Bacharelado em Ciência da Computação, na disciplina de Estrutura de Dados II.

## 📚 Descrição

A criação deste editor de texto busca explorar o uso adequado de estruturas de dados para manipular conteúdo textual de forma eficiente e estruturada. O projeto utiliza uma **lista estática** para representar linhas individuais de texto e uma **lista dinâmica circular com nó cabeçalho** para gerenciar o conjunto completo das linhas do editor.

- Cada **linha** do texto é armazenada em uma estrutura estática com tamanho máximo fixo e tamanho lógico controlado.
- O **conjunto das linhas** é gerenciado por uma lista dinâmica circular, onde cada nó aponta para uma linha da lista estática.
- O uso do **nó cabeçalho** facilita operações como inserção, remoção e navegação no texto sem necessidade de percorrer toda a lista.

Essa combinação permite um bom equilíbrio entre **desempenho** (manipulação eficiente de cada linha) e **flexibilidade** (gerenciamento dinâmico do texto completo).

## 🛠️ Funcionalidades

- Inserção de novas linhas de texto
- Edição de linhas existentes
- Remoção de linhas
- Navegação entre linhas
- Representação eficiente da estrutura do texto

## 💡 Objetivo

Demonstrar a importância da escolha apropriada de estruturas de dados na construção de aplicações como editores de texto, onde a eficiência no uso de memória e velocidade de resposta são cruciais.
