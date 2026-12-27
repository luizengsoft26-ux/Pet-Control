> Nota desta entrega: este relatório descreve a versão recebida na pasta original. A versão modularizada recompila com sucesso; a suíte `testar.py` não foi reexecutada após as alterações.

# Verificação do Pet Control 4

Validação executada em Windows em 18 de novembro de 2026, após compilar o código-fonte entregue.

## Compilação

- Compilador: TDM-GCC/MinGW 4.9.2.
- Padrão: C++11.
- Opções: `-std=c++11 -Wall -Wextra -Wpedantic -Werror -O2 -static`.
- Resultado final: compilação aprovada sem avisos.
- Dependências inspecionadas no executável: bibliotecas nativas KERNEL32.dll e msvcrt.dll; nenhuma DLL adicional do MinGW.

## Testes de integração

O script `testar.py` executou **31 verificações**, todas aprovadas. Ele inicia o executável de verdade, envia entradas pelos menus e confere saídas e arquivos persistidos em bases temporárias.

| Nº | Verificação | Resultado |
|---|---|---|
| 1 | Inicializacao vazia e entradas numericas invalidas sem travamento | Aprovado |
| 2 | Cadastro de tutores e animais com validacao de nome, telefone, email e idade | Aprovado |
| 3 | Strings com espacos e acentos persistem e podem ser pesquisadas | Aprovado |
| 4 | Agendamento de consulta vincula tutor, animal, servico e valor | Aprovado |
| 5 | Matriz bloqueia sobreposicao no mesmo setor durante toda a duracao | Aprovado |
| 6 | Mesmo animal nao pode ocupar dois setores simultaneamente | Aprovado |
| 7 | Setores distintos aceitam animais distintos e intervalos adjacentes | Aprovado |
| 8 | Datas impossiveis, datas passadas e servicos apos fechamento sao rejeitados | Aprovado |
| 9 | Horario fora de intervalos e confirmacao negativa nao criam agendamento | Aprovado |
| 10 | Reagendamento ignora a propria reserva e matriz diaria exibe IDs | Aprovado |
| 11 | Reagendamento com conflito conserva horario anterior | Aprovado |
| 12 | Cancelamento libera a matriz e conserva o registro cancelado | Aprovado |
| 13 | Inativacao de animal, transferencia e inativacao de tutor respeitam vinculos | Aprovado |
| 14 | Consulta e vacina geram historico, valores em centavos e retorno validado | Aprovado |
| 15 | Matriz anual soma somente atendimentos efetivos | Aprovado |
| 16 | Vacina antiga inserida depois nao substitui retorno da aplicacao mais recente | Aprovado |
| 17 | Retorno sem data aparece no acompanhamento sem declarar vacinacao completa | Aprovado |
| 18 | Atendimento direto e conclusao de agenda nao aceitam o futuro | Aprovado |
| 19 | Servico personalizado e alteracao de preco preservam reservas anteriores | Aprovado |
| 20 | Servico inativo nao pode receber novos agendamentos | Aprovado |
| 21 | Fim de entrada descarta formulario incompleto sem corromper base | Aprovado |
| 22 | Alteracao de tutor e persistencia apos reiniciar | Aprovado |
| 23 | Demonstracao conclui atendimento e impede dupla conclusao | Aprovado |
| 24 | Registro direto nao duplica servico ja vinculado a agenda na data | Aprovado |
| 25 | Exclusao logica conserva historico e novos animais recebem IDs novos | Aprovado |
| 26 | Base de demonstracao e base principal sao independentes | Aprovado |
| 27 | Arquivo incompleto e recusado sem sobrescrever dados originais | Aprovado |
| 28 | Base valida volta a abrir apos restauracao | Aprovado |
| 29 | Falha ao salvar e visivel e nao destroi o arquivo anterior | Aprovado |
| 30 | Capacidade de 100 tutores e 100 animais e respeitada sem ultrapassar vetores | Aprovado |
| 31 | Calendario diferencia fevereiro comum de ano bissexto | Aprovado |

## Inicialização e recompilação

Também foram executados `iniciar.bat`, `demonstrar.bat` e `compilar.bat` em uma cópia temporária. Os três finalizaram com sucesso. Os iniciadores gravaram os dados na pasta do programa mesmo quando chamados a partir de outra pasta.

## Escopo da validação

Os testes verificam os fluxos funcionais e condições de erro listados. A suíte foi executada por entrada e saída de console; não representa teste de toda combinação de entradas nem teste em outras versões do Windows ou outros sistemas operacionais. A aplicação deve ser utilizada por uma janela por base de dados, conforme o guia.

Para reproduzir, execute `python testar.py` na pasta do pacote. É necessário Python 3 apenas para os testes; executar PetControl.exe não exige Python.
