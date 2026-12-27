# Pet Control 4

Sistema de console para gestão de uma clínica veterinária e pet shop, desenvolvido em C++11 com programação estruturada. Esta versão evolui o cadastro de animais do projeto original, implementa os módulos de consulta e histórico e acrescenta tutores, serviços e agendamentos.

O pacote contém o código-fonte comentado, um executável para Windows, atalhos de inicialização e testes de integração. Não precisa de internet, banco de dados externo ou instalação para executar.

## Executar no Windows

1. Extraia **todo o ZIP** para uma pasta com permissão de escrita, por exemplo, uma pasta na Área de Trabalho. Não execute de dentro do ZIP.
2. Abra **demonstrar.bat** para iniciar com dois tutores, três animais, três agendamentos e dois atendimentos fictícios.
3. Para começar um cadastro vazio, abra **iniciar.bat**.
4. Digite o número de uma opção e pressione Enter. Para encerrar, use `0` no menu principal.

O executável já está compilado. Os arquivos `.bat` garantem que os dados sejam gravados na pasta do programa. Por terminal, entre nessa pasta e execute:

```powershell
.\PetControl.exe --demo
# Ou, para usar a base principal:
.\PetControl.exe
```

Use **uma janela por base de dados de cada vez**. Os dois modos têm arquivos diferentes, mas duas janelas do mesmo modo não sincronizam alterações. Não mova a pasta enquanto o programa estiver aberto.

As mensagens fixas do console usam português sem acentos para compatibilidade com consoles antigos. Os dados digitados aceitam espaços e acentos em UTF-8. Se um terminal antigo apresentar caracteres incorretos, use o Windows Terminal ou nomes sem acentos na apresentação.

## Roteiro para a apresentação

Os IDs abaixo correspondem à primeira abertura do modo de demonstração. As datas são calculadas a partir do relógio local do computador nessa abertura. O menu inicial informa a data em uso.

| Etapa | O que fazer | O que explicar |
|---|---|---|
| 1 | Abra `demonstrar.bat`; selecione `2` | Cada animal é uma `struct Animal`, ligada a um tutor por ID. |
| 2 | Entre em `10`, selecione `2` e volte com `0` | Clientes têm nome completo, telefone e e-mail armazenados em `string`. |
| 3 | Entre em `11`, selecione `2` e informe a data de amanhã | A matriz mostra os horários de 08:00 a 17:30 em três setores. Às 09:00, Rex ocupa Veterinário e Mel ocupa Banho. |
| 4 | No menu da agenda, selecione `1`; animal `2`; serviço `1`; amanhã; `09:30` | O sistema recusa a consulta: o Veterinário já está ocupado até 10:00. A matriz participa da validação. |
| 5 | Selecione `1`; animal `2`; serviço `1`; amanhã; `10:00`; observação livre; confirme com `1` | O novo agendamento é criado e ocupa dois blocos de 30 minutos. |
| 6 | Ainda na agenda, selecione `6`; ID `3`; escreva uma descrição e confirme com `1` | O atendimento fictício de ontem é concluído e passa para o histórico. Não se conclui um agendamento futuro. |
| 7 | Volte com `0`; selecione `8`; animal `2` | O histórico da Luna mostra a vacina e a consulta concluída, com datas, valores e descrição. |
| 8 | Selecione `13` e informe o ano atual | Uma segunda aplicação de matrizes contabiliza atendimentos por serviço e mês. |
| 9 | Selecione `10`, depois `1`, e cadastre um tutor; volte com `0`; selecione `1` para cadastrar seu animal | Demonstre a relação entre dois vetores de registros e a validação de entradas. |
| 10 | Saia com `0` e abra novamente `demonstrar.bat` | Os dados permanecem salvos. |

Para repetir a demonstração do início, feche todas as janelas do modo demo e **renomeie** `dados_demo.txt` para um nome de cópia, como `dados_demo_ensaio1.txt`. Ao abrir novamente, uma nova base fictícia será criada com datas atualizadas. O arquivo `dados_petcontrol.txt` não participa dessa operação.

## Funcionalidades

| Menu principal | Função |
|---|---|
| 1 a 5 | Cadastrar, listar, buscar por ID ou trecho do nome, alterar e inativar animais. |
| 6 | Registrar uma consulta já realizada, sem agendamento anterior. |
| 7 | Registrar uma vacina aplicada, com nome e próxima dose informada. |
| 8 | Consultar atendimentos e agendamentos de um animal, inclusive inativo. |
| 9 | Acompanhar animais sem registro vacinal, sem data de retorno ou com retorno para hoje/vencido. |
| 10 | Cadastrar, listar, alterar e inativar clientes/tutores. |
| 11 | Agendar, visualizar a matriz diária, listar, reagendar, cancelar e concluir atendimentos. |
| 12 | Consultar o catálogo, cadastrar serviços, alterar preço/duração e ativar/inativar serviços. O catálogo inicial inclui Pet-Hotel, DayCare, atendimento clínico, exames, medicamentos, Taxi-Dog, adestramento, clube, benefícios e CRM. |
| 13 | Consultar quantidades por serviço e mês e os valores dos atendimentos realizados no ano. |
| 14 | Tentar salvar os dados manualmente. |
| 0 | Salvar alterações pendentes e encerrar. |

O catálogo inicial contém 20 serviços. Os serviços novos entram no mesmo fluxo de cadastro, disponibilidade, agendamento, conclusão, histórico e relatório; os itens novos começam com preço zero para que o petshop informe os valores reais pelo menu 12 antes de cobrar. Ao abrir uma base antiga com espaço no catálogo, os serviços são acrescentados sem alterar os IDs ou os históricos existentes. A ficha do atendimento pede detalhes orientados ao tipo de serviço, como resultado de exame, medicamento e dose, rota do Taxi-Dog, cuidados de hospedagem ou plano contratado.

Ao existir um agendamento, use **Agenda → Concluir atendimento** para registrar sua realização. Os menus 6 e 7 atendem registros avulsos e recusam o registro quando já existe um agendamento não cancelado do mesmo serviço, para o mesmo animal e data.

## Uso dos conteúdos da disciplina

O arquivo entregue utiliza **C++11**, inclusive `std::string`. Embora o pedido descreva C, `std::string` pertence a C++; manter C++ é necessário para preservar a representação de texto da versão fornecida. Os arquivos em `modulos` são incluídos por `PetControl.cpp` e não devem ser compilados individualmente. A organização mantém funções livres, condicionais, repetições, `switch`, vetores fixos, passagem por referência e busca sequencial; não há classes de negócio com métodos, herança ou interfaces gráficas.

| Conteúdo | Onde localizar no código | Uso efetivo |
|---|---|---|
| `struct` | `Tutor`, `Animal`, `Servico`, `Agendamento`, `Atendimento`, `Data` e `Sistema` | Reunir atributos que pertencem ao mesmo registro. |
| Vetores de registros | `sistema.animais`, `sistema.tutores` e demais vetores | Guardar e percorrer os cadastros sem vetores paralelos para seus atributos. |
| Matriz de inteiros | `montarAgenda`, `disponivel`, `exibirAgenda` | `agenda[HORARIOS][SETORES]`: linha = bloco de 30 minutos, coluna = setor, conteúdo = ID do agendamento ou zero. Impede conflitos e alimenta a visualização. |
| Matrizes de relatório | `relatorio` | `quantidade[MAX_SERVICOS][12]` e `valores[MAX_SERVICOS][12]`: linha = serviço, coluna = mês. Somam os atendimentos realizados. |
| `string` | Campos de nome, espécie, raça, contato, observação e descrição | Entrada com `getline`, pesquisa com `find`, remoção de espaços nas extremidades, composição de mensagens e persistência. |
| Modularização | `modulos/cadastros.inc`, `catalogo.inc`, `agenda.inc`, `historico_relatorios.inc`, `relatorios.inc` e `aplicacao.inc` | Separar cadastros, catálogo, agenda, prontuário, relatórios e inicialização. `PetControl.cpp` inclui os módulos em uma ordem única de compilação. |
| Ordenação | `listarAgendamentos` | Ordenação por inserção de um vetor auxiliar de índices para exibir a agenda por data e hora. |
| Arquivos | `salvar` e `carregar` | Gravação textual versionada e leitura validada. |

Por exemplo, onde antes havia `ids[i]`, `idades[i]` e um trecho calculado do vetor de caracteres, agora os dados ficam juntos em `sistema.animais[i].id`, `sistema.animais[i].idade` e `sistema.animais[i].nome`. O índice do vetor localiza um registro completo.

A função `disponivel` monta a matriz do dia escolhido e percorre **todos** os blocos da duração do serviço na coluna do setor. Depois verifica se o mesmo animal já ocupa outro setor no intervalo. `reagendar` ignora a reserva que está sendo alterada; um cancelamento deixa de ocupar a matriz.

Há recursos auxiliares da biblioteca padrão: fluxos de texto, arquivo, data/hora e exceções para fim de entrada e falhas de leitura. Os vetores de registros têm capacidade fixa; `string` administra internamente a memória dos textos. As chamadas de Windows ficam condicionadas a `_WIN32`, para configurar o console e substituir o arquivo completo.

## Regras e limites assumidos

- Capacidade total por base: **100 tutores, 100 animais, 20 serviços, 1.000 agendamentos e 2.000 atendimentos**. Os 20 serviços iniciais já contam nesse limite.
- Os limites de cadastros incluem registros inativos. IDs são sequenciais e **não são reutilizados**, evitando que históricos antigos passem a apontar para outro animal ou tutor. Isso atualiza a regra de reutilização de posições do protótipo.
- A exclusão é lógica. Animais com agendamentos pendentes precisam ter esses agendamentos resolvidos antes de serem transferidos ou inativados. Tutores com animais ativos ou agendamentos pendentes não podem ser inativados.
- Atendimento das 08:00 às 18:00, em blocos de 30 minutos, com um atendimento simultâneo por setor. O último horário inicial possível é 17:30, desde que o serviço caiba até 18:00. Pet-Hotel e DayCare são registrados como reservas de check-in/serviço na data e horário selecionados; esta versão ainda não controla ocupação por várias diárias, capacidade de baias/vagas, retirada em outro dia ou cobrança recorrente de clube/benefícios. Não há calendário de feriados, fechamento aos domingos ou escala individual de profissionais.
- Os setores são Veterinário, Banho e Estética. Nesta modelagem, o serviço combinado “Banho e tosa” usa uma estação completa de Estética e ocupa essa estação durante duas horas.
- Novos agendamentos e reagendamentos não podem começar no passado. É possível concluir um agendamento após seu horário inicial, inclusive de dias anteriores. Consultas e vacinas avulsas aceitam datas passadas e de hoje.
- Preço, duração, setor e ID do tutor são copiados para a reserva. Mudanças posteriores no catálogo não alteram reservas existentes. Ao reagendar, essas condições são mantidas.
- Valores são armazenados em **centavos inteiros**, sem arredondamento de ponto flutuante. O relatório mostra valores de serviços realizados, não comprovação de pagamento, caixa ou lucro.
- A ficha por animal mostra os serviços prestados e o valor registrado por atendimento; o relatório anual consolida quantidade e valores por serviço e mês. São valores informados nos atendimentos, não caixa, cobrança recorrente ou confirmação de pagamento. O CRM registra notas de contato no histórico de atendimento, sem funil comercial ou lembretes automáticos. O controle vacinal considera o registro de aplicação mais recente e a próxima dose informada pelo usuário. Se duas aplicações têm a mesma data, prevalece a última cadastrada para esse resumo. O histórico preserva todas. Não há cálculo de protocolo por vacina nem carteira vacinal completa.
- Busca por trecho de nome diferencia letras maiúsculas, minúsculas e acentos. Idade é informada em anos inteiros; `0` representa menos de um ano.
- Datas válidas vão de 1900 a 2100; preços de 0 a 99.999,99; durações de 30 a 240 minutos. Textos têm limites em bytes indicados na validação; caracteres acentuados podem ocupar mais de um byte.

## Gravação e recuperação

Cada operação confirmada é salva automaticamente:

- `dados_petcontrol.txt`: cadastros principais, criados na primeira execução normal.
- `dados_demo.txt`: dados fictícios, criados na primeira execução com `--demo`.
- Arquivos com sufixo `.tmp`: gravação temporária. O arquivo principal só é substituído depois que a gravação termina com sucesso.

O arquivo tem versão, contadores e um campo por linha; isso conserva espaços nos textos. Ao abrir, o programa valida limites, IDs, datas, vínculos, conflitos de agenda e correspondência entre conclusão e histórico. Se a leitura falhar, ele mostra o erro e encerra **sem sobrescrever o arquivo**.

Faça cópias dos arquivos de dados com o programa fechado. Se houver erro de leitura, preserve o arquivo com problema e restaure uma cópia válida. Para iniciar uma base nova, renomeie o arquivo existente com o programa fechado. O programa não faz migração de formatos de outras versões.

Se a gravação falhar, o programa avisa que a alteração está apenas na memória. Verifique espaço e permissão de escrita e tente a opção 14. Uma tentativa de sair com alterações pendentes e falha de gravação mantém o menu aberto. Encerrar à força o processo pode perder alterações ainda não salvas.

## Compilar e executar os testes

Abra `compilar.bat`, ou use um compilador com C++11 habilitado:

```powershell
g++ -std=c++11 -Wall -Wextra -Wpedantic -Werror -O2 -static -mconsole PetControl.cpp -o PetControl.exe
```

Feche o executável antes de recompilar. No Dev-C++ ou Code::Blocks, selecione um projeto de **console C++**, adicione `PetControl.cpp` e habilite `-std=c++11` e o subsistema de console nas opções do compilador. Não compile como C.

O executável deste pacote foi construído com **TDM-GCC/MinGW 4.9.2**, em Windows, com `-Wall -Wextra -Wpedantic -Werror`, sem avisos no resultado final. A compilação estática dispensa as DLLs do MinGW; permanecem apenas dependências nativas do Windows. Para Linux/macOS, compile o fonte para o sistema de destino; o binário entregue é para Windows e a execução nesses outros sistemas não foi verificada.

Os arquivos `modulos/*.inc` fazem parte do código-fonte. Compile somente `PetControl.cpp` pelo `compilar.bat`; o executável incluso foi gerado dessa versão. O relatório `TESTES.md` acompanha a versão de origem e não foi reexecutado contra esta reorganização.

Para repetir as verificações automatizadas, instale/use Python 3 e execute na pasta do pacote:

```powershell
python testar.py
```

O script usa apenas a biblioteca padrão, cria bases temporárias e não altera seus cadastros. O resumo dos testes executados está em `TESTES.md`.

## Texto sugerido para atualizar a metodologia do trabalho

O Pet Control utiliza programação estruturada em C++11, com funções específicas para cadastro, consulta, agendamento, validação e persistência. As estruturas `Tutor`, `Animal`, `Servico`, `Agendamento` e `Atendimento` agrupam os atributos de cada entidade e são armazenadas em vetores de capacidade fixa. A relação entre os registros é feita por identificadores sequenciais preservados mesmo após a inativação.

Os campos textuais utilizam `string`, permitindo entrada de nomes completos, pesquisa por trecho e armazenamento de descrições. Uma matriz de inteiros representa a ocupação diária dos setores em blocos de 30 minutos; além de exibir a agenda, essa matriz é consultada para impedir reservas conflitantes. Matrizes adicionais consolidam quantidades e valores de atendimentos por serviço e mês. Os dados são gravados em arquivo textual, com validação na leitura e salvamento após operações confirmadas.

Esse texto substitui a justificativa antiga de contornar a ausência de `struct`, matrizes e strings. Os arquivos originais usados como referência foram preservados.
