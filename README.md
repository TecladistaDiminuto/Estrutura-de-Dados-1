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

---

# PERGUNTAS SOBRE O TRABALHO:
## 23/09 - PROPOSTA

---

1. **Qual o problema/projeto proposto?**
> Criação de sistema de chamado voltados para o setor da TI na organização de solicitações de assistência técnica.

--- 

2. **Quais TADS precisarão ser implementadas?**
> No início do projeto, foi entendido que o conceito de TAD estivesse sido atribuído à quantidade de arquivos .c e .h. Vou continuar com esta linha de pensamento. No projeto, existe o arquivo **Chamado (.c & .h)**, este arquivo faz a criação e faz os atributos dos chamados; **Entidades (.c & .h)** lista todos os agentes do sistemas, ou seja, técnicos e usuários; **Fila_Chamados (.c & .h)** faz a lista dos chamados, contendo atributos como a descrição do chamado, identificação, nome do solicitante e etc; **Menu (.c & .h)** faz a interação com o usuário e define as opções.

---

3. **Quais operações cada TAD deve ter?**
> Foi respondido na questão anterior.
---

4. **Como se dará o relacionamento entre os TADS (serão independentes, um dentro de outro, um contendo uma lista do outro, etc)?**
> Tudo começa com *Entidades*. Depois vem os *Chamados*, que depende da *Entidade* para saber qual o usuário está solicitando. *Fila_Chamados* que usa as duas implementações para saber quem é o solicitante, qual o chamado referente e qual o técnico que irá resolver o chamado. tTdo isso será manipulado em *Menu*, onde mostra as opções de interação que o usuário pode fazer.
---

5. **Qual a vantagem da sua abordagem em relação a uma abordagem sem nenhum TAD?**
> Sem isso, seria complicado fazer todas as implementações num mesmo arquivo. Exemplo, daria para fazer isso isso tudo no arquivo main.c, mas graças aos cabeçalhos (.h) e às funções (.c),além de ser mais fácil a sua manutenção pelo fato de não envolver a main, seus arquivos podem ser usados em outros projetos, só fazendo adaptações.
---


## 30/09 - PRIMEIRA VERSÃO
1. **Quais atributos você precisou colocar em cada TAD implementado?**
> Em "Chamados" tem: 
- typedef struct_ {int id_chamado; Usuario solicitante; Tecnico tecnico_responsavel; char descricao[255]; char resposta[255]; int status; // 0 - Aberto, 1 - Em andamento, 2 - Concluído} Chamado. 

> Em "Entidades" tem:
- typedef struct {int id; char nome[100]; char departamento[100]} Usuario.
- typedef struct {int id; char nome[100]; char especialidade[255]} Tecnico;

> Em "Fila_Chamados" tem:
- typedef struct {Chamado* elementos; int capacidade; int inicio; int fim; int tamanho} Fila_Chamados;

2. **O seu programa principal consegue acessar e modificar esses atributos dos seus TADs diretamente?**
> R: Não. Nesta forma ele só faz as inserções, ou seja, faz novos cadastros. Apesar de ter um módulo em que muda o status de um chamado "aberto" para, ou "Em andamento" ou "Concluído". 

3. **Se você tivesse que mudar o nome de um atributo, quais arquivos você precisaria editar?**
>R: Os arquivos de implementação (.h) principalmente, Entidades e Chamado. Esses arquivos mexem diretamente nas caraterísticas dos chamados e das entidades do sistema. 

4. **Em que momentos/situações do seu programa principal você aloca/realoca memória para os TADs?**
>R: Quando é feito novos cadastros de entidades e chamados.

5. **Em que momentos/situações do seu programa principal você libera a memória alocada para os TADs?**
>R: Quando o chamado é finalizado.
---
## ALTERAÇÃO PARA A VERSÃO FINAL
- **Passe Passar as structs dos arquivos .h para os arquivos .c, fazendo as alterações necessárias para que seu programa continue funcionando.**

> Mudança feita. Foi feita toda reescrita do algoritmo para adaptar à exigência.
> _"Antes, o .h mostrava a struct e qualquer um podia mexer nos campos. Agora o .h só mostra as operações e a struct fica escondida no .c, então os dados só mudam pelas funções do TAD, e eu posso trocar a implementação sem quebrar quem usa." - Claude_ 

---

## 07/10 - Versão Final

1. **Que alterações você teve que fazer (além de mover as structs de arquivo) para o seu projeto continuar funcionando?**
>  A principal coisa feito foi o menu em que o usuário faz a participação e a criação dos "bancos de dados" simples de CSV. Mudanças nos Switch Cases, que é fundamental nas decisões do algoritmo com base na entrada do usuário. Manipulação de arquivo com o Fgets.

2. **O seu programa principal consegue acessar e modificar esses atributos dos seus TADs diretamente?** 
> Não. A main apenas faz a execução, não consegue alterar nada diretamente.

3. **Se você tivesse que mudar o nome de um atributo, quais arquivos você precisaria editar?**
> Os arquivos .h, pois é lá que estão todas as instruções de execuções, como nome de variável, estrutura, funções e etc.

4. **Você achou a alteração vantajosa ou desvantajosa para o seu projeto e por quê?**
> Vantajosa porque a alteração é apenas em um arquivo só. Muito mais acessível. Envolve **encapsulamento**, **liberdade para mudar por dentro** e infere um significado real de um **TAD**, que é um tipo descrito pelas suas operações, não pela sua representação.

5. **De forma bem breve, quais operações são passíveis de executar no menu do seu programa? Alguma delas não funciona como você gostaria? O que falta?**
> Na nova versão, Temos "Cadastro", "Chamado" e "Sair". Ao selecionar "Cadastro", cadastra o usuário, técnico ou volta à tela anterior. Ao cadastrar, vai pedir os atributos. Em "Chamados", tem "Iniciar um chamado", "Chamados Pendentes" e "Chamados finalizados". "Iniciar um chamado" escreve um novo chamado e armazena em Chamados.csv. "Chamados Pendentes" lista todos os chamados que estão em aberto. "Chamados finalizados" lista todos os chamados finalizados.

