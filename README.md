# Estrutura-de-Dados-1
Inclui os trabalhos e arquivos referentes à esta disciplina

O objetivo deste trabalho consiste em fazer um sistema de chamados

Algumas anotações importantes sobre o trabalho construído:
1. o trabalho foi construído unicamente, ou seja, sozinho, sem nenhuma ajuda humana na construção do código.
2. o trabalho foi construído sob instrução da Inteligência Artificial GEMINI, CHAT GPT e COPILOT.

Conceitos universais:
"#include [arquivo]": ele inclui o conteúdo (código) de um arquivo inteiramente. Sua importância se dá na praticidade de não precisar rescrever. O #include é processado pelo pré-processador do C antes da compilação de fato. Ele literalmente pega todo o texto do arquivo especificado e insere exatamente no local daquela linha.

"#ifndef [arquivo]": na tradução "If Not Defined", ou seja, se não estiver definido. Este avaliador analisa se o código que está puxando existe este arquivo. Se falso, se não tiver, então vai "copiar" e "colar" no código precendente.

"#define [arquivo]": na tradução "Define". Este é um comando para executar o código caso a condição do ifndef seja verdadeira, ou seja, se o código não existe no arquivo precendente.

"endif": marca o fim da avaliação condicional. é como se fosse um end if normal que encerra uma condição.

## Conceitos Gerais do Pré-processador C

- `#include <arquivo.h>` ou `#include "arquivo.h"`:
  Funciona como um "copiar e colar" automático do conteúdo do arquivo indicado diretamente na linha onde foi chamado. Evita a reescrita de código e permite a modularização das TADs.

- `#ifndef NOME_DO_GUARDA` ("If Not Defined"):
  Verifica se a etiqueta/macro (ex: `ENTIDADES_H`) já foi registrada na memória do compilador. 
  - Se NÃO foi definida (Verdadeiro): O compilador lê e processa o conteúdo do arquivo.
  - Se JÁ foi definida (Falso): O compilador pula todo o conteúdo até o `#endif`, evitando duplicar as `structs` e funções na compilação.

- `#define NOME_DO_GUARDA`:
  Cria e registra a etiqueta/macro na memória do compilador logo no primeiro acesso ao arquivo, garantindo que leituras futuras acionem a trava de segurança.

- `#endif`:
  Marca o término do bloco condicional iniciado pelo `#ifndef` (equivalente ao `End If` do VBA).

- `typedef struct {} [nome]`:
  Typedef struct é como se fosse a criação de tabela, onde as características e atributos são passadas dentro desta função

- `Const` (constante):
  Indica que um valor passado como parâmetro para a função é de **somente leitura**.
  Funciona como uma trava de segurança que impede a função de alterar ou corromper o texto/dado original.

### Quando utilizar Ponteiros (`*`)?

1. **Modificação Direta:** Para permitir que uma função altere os valores da variável/struct original.
2. **Eficiência de Memória:** Para passar estruturas grandes sem precisar de criar cópias pesadas na memória.
3. **Cadeias de Caracteres (Strings):** Para apontar para o início de textos (`const char*`).
4. **Manipulação de TADs:** Para atualizar diretamente o estado de estruturas dinâmicas ou coleções (como a `FilaChamados*`).

## PERGUNTAS SOBRE O TRABALHO:
# 23/09 - PROPOSTA

---
1. **Qual o problema/projeto proposto?**
  R: Criação de sistema de chamado voltados para o setor da TI na organização de solicitações de assistência técnica.
--- 
2. **Quais TADS precisarão ser implementadas?**
  R: No início do projeto, foi entendido que o conceito de TAD estivesse sido atribuído à quantidade de arquivos .c e .h. No projeto, existe o arquivo **Chamado (.c & .h)**, este arquivo faz a criação e faz os atributos dos chamados; **Entidades (.c & .h)** lista todos os agentes do sistemas, ou seja, técnicos e usuários; **Fila_Chamados (.c & .h)** faz a lista dos chamados, contendo atributos como a descrição do chamado, identificação, nome do solicitante e etc.

---

3. **Quais operações cada TAD deve ter?**
  R: foi respondido na questão anterior.
---

4. **Como se dará o relacionamento entre os TADS (serão independentes, um dentro de outro, um contendo uma lista do outro, etc)?**
  R: Tudo começa com Entidades. Depois vem os chamados, que depende da Entidade para saber qual o usuário está solicitando. Por fim Fila_Chamados que usa as duas implementações para saber quem é o solicitante, qual o chamado referente e qual o técnico que irá resolver o chamado.
---

5. **Qual a vantagem da sua abordagem em relação a uma abordagem sem nenhum TAD?**
  R: Sem isso, seria complicado fazer todas as implementações num mesmo arquivo. Exemplo, daria para fazer isso isso tudo no arquivo main.c, mas graças aos cabeçalhos (.h) e às funções (.c),além de ser mais fácil a sua manutenção pelo fato de não envolver a main, seus arquivos podem ser usados em outros projetos, só fazendo adaptações.

# 30/09 - PRIMEIRA VERSÃO
1. **Quais atributos você precisou colocar em cada TAD implementado?**
  R: Em "Chamados" tem: 
> typedef struct {int id_chamado; Usuario solicitante; Tecnico tecnico_responsavel; char descricao[255]; char resposta[255]; int status; // 0 - Aberto, 1 - Em andamento, 2 - Concluído} Chamado. 

Em "Entidades" tem:
> typedef struct {int id; char nome[100]; char departamento[100]} Usuario.

> typedef struct {int id; char nome[100]; char especialidade[255]} Tecnico;

Em "Fila_Chamados" tem:
> typedef struct {Chamado* elementos; int capacidade; int inicio; int fim; int tamanho} Fila_Chamados;

2. **O seu programa principal consegue acessar e modificar esses atributos dos seus TADs diretamente?**
  R: Sim. Eles têm as funções de criar, alterar e excluir.

3. **Se você tivesse que mudar o nome de um atributo, quais arquivos você precisaria editar?**
  R: Os arquivos de implementação (.h) principalmente. Acredito que .c também, caso faça uma referência ao atributo de maneira estática.

4. **Em que momentos/situações do seu programa principal você aloca/realoca memória para os TADs?**
  R: Quando é feito novos cadastros de entidades e chamados.

5. **Em que momentos/situações do seu programa principal você libera a memória alocada para os TADs?**
  R: Quando o chamado é finalizado.

# 07/10 - Versão Final

1. **Que alterações você teve que fazer (além de mover as structs de arquivo) para o seu projeto continuar funcionando?**
  R: Basicamente chamei as fiz as implementações e coloquei funções nos arquivos .c e na main eu apenas executei o que havia sido escrito no .c e implementado no .h.

2. **O seu programa principal consegue acessar e modificar esses atributos dos seus TADs diretamente?** 
  R: Não. A main apenas faz a execução, não consegue alterar nada diretamente.

3. **Se você tivesse que mudar o nome de um atributo, quais arquivos você precisaria editar?**
  R: Os arquivos .h, pois é lá que estão todas as instruções de execuções, como nome de variável, estrutura, funções e etc.

4. **Você achou a alteração vantajosa ou desvantajosa para o seu projeto e por quê?**
 R: Vantajosa porque a alteração é apenas em um arquivo só. Muito mais acessível.

5. **De forma bem breve, quais operações são passíveis de executar no menu do seu programa? Alguma delas não funciona como você gostaria? O que falta?**
  R: 