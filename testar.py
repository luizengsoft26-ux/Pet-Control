"""Testes de integracao reais do executavel; apenas biblioteca padrao do Python 3.
Uso: python testar.py [--exe PetControl.exe] [--trabalho PASTA]
As bases sao temporarias. Nao modifica os cadastros da demonstracao ou do usuario.
"""
import argparse
import datetime as dt
import pathlib
import subprocess
import tempfile
import json

parser = argparse.ArgumentParser()
parser.add_argument('--exe', default=str(pathlib.Path(__file__).with_name('PetControl.exe')))
parser.add_argument('--trabalho', default=None)
parser.add_argument('--relatorio', default=None)
args = parser.parse_args()
exe = pathlib.Path(args.exe).resolve()
today = dt.date.today()
date = lambda days: (today + dt.timedelta(days=days)).strftime('%d/%m/%Y')
checks = []


def check(description, condition):
    if not condition:
        raise AssertionError(description)
    checks.append(description)
    print('OK:', description)


def run(folder, values, demo=False, status=0):
    text = '\n'.join(str(x) for x in values) + ('\n' if values else '')
    p = subprocess.run([str(exe)] + (['--demo'] if demo else []), cwd=folder,
                       input=text.encode('utf-8'), stdout=subprocess.PIPE,
                       stderr=subprocess.STDOUT, timeout=15)
    output = p.stdout.decode('utf-8', errors='replace')
    (folder / 'ultima_execucao.log').write_text(output, encoding='utf-8')
    if p.returncode != status:
        raise AssertionError(f'Saida {p.returncode}, esperada {status}: {output[-4000:]}')
    return output


def read_db(folder, demo=False):
    fields = iter((folder / ('dados_demo.txt' if demo else 'dados_petcontrol.txt')).read_text(encoding='utf-8').splitlines())
    assert next(fields) == 'PETCONTROL_4_V1'
    counts = [int(next(fields)) for _ in range(5)]
    schemas = [
        'id nome telefone email ativo',
        'id tutorId nome especie raca idade ativo',
        'id nome setor blocos preco vacina ativo',
        'id animalId tutorId servicoId dia mes ano inicio blocos setor preco status observacao',
        'id animalId tutorId servicoId agendamentoId dia mes ano valor descricao vacina doseDia doseMes doseAno',
    ]
    result = {}
    for name, schema, n in zip(['tutores','animais','servicos','agenda','historico'], schemas, counts):
        result[name] = [dict((k, next(fields)) for k in schema.split()) for _ in range(n)]
    assert next(fields) == 'FIM'
    return result


with tempfile.TemporaryDirectory(prefix='petcontrol_testes_', dir=args.trabalho) as tmp:
    root = pathlib.Path(tmp)
    base = root / 'normal'; base.mkdir()
    out = run(base, ['abc', '-1', '999999999999999999', '2', '0'])
    check('Inicializacao vazia e entradas numericas invalidas sem travamento',
          out.count('Entrada invalida.') == 3 and 'Nenhum animal cadastrado.' in out)

    out = run(base, [10, 1, '', 'João da Silva', '123', '(75) 99999-1234', 'invalido', 'joao@example.com',
                     1, 'Maria Souza', '75988887777', '', 0,
                     1, 1, 'Café com Leite', 'Gato', 'SRD', '-3', 'abc', 2,
                     1, 2, 'Rex', 'Cachorro', 'Poodle', 4, 0])
    db = read_db(base)
    check('Cadastro de tutores e animais com validacao de nome, telefone, email e idade',
          len(db['tutores']) == 2 and len(db['animais']) == 2 and db['animais'][0]['idade'] == '2')
    out = run(base, [2,3,2,'Café',0])
    check('Strings com espacos e acentos persistem e podem ser pesquisadas',
          'Café com Leite' in out and 'João da Silva' in out and '�' not in out)

    out = run(base, [11,1,1,1,date(1),'09:00','Primeira consulta',1,0,0])
    check('Agendamento de consulta vincula tutor, animal, servico e valor',
          'Agendamento criado com ID 1' in out and read_db(base)['agenda'][0]['preco'] == '12000')
    out = run(base, [11,1,2,2,date(1),'09:30',0,0])
    check('Matriz bloqueia sobreposicao no mesmo setor durante toda a duracao',
          'Conflito: setor ocupado' in out and len(read_db(base)['agenda']) == 1)
    out = run(base, [11,1,1,3,date(1),'09:30',0,0])
    check('Mesmo animal nao pode ocupar dois setores simultaneamente', 'Conflito: animal ja possui' in out)
    out = run(base, [11,1,2,3,date(1),'09:00','Banho',1,1,2,4,date(1),'10:00','Tosa',1,0,0])
    check('Setores distintos aceitam animais distintos e intervalos adjacentes', len(read_db(base)['agenda']) == 3)

    out = run(base, [11,1,2,1,'31/02/2027',date(-1),'09:00',1,2,4,date(1),'17:30',
                     1,2,1,date(2),'09:15','10:00','',0,0,0])
    check('Datas impossiveis, datas passadas e servicos apos fechamento sao rejeitados',
          'Data invalida.' in out and 'agendar no passado' in out and 'ultrapassa o fechamento' in out)
    check('Horario fora de intervalos e confirmacao negativa nao criam agendamento',
          'Horario invalido.' in out and len(read_db(base)['agenda']) == 3)
    out = run(base, [11,4,1,date(1),'09:00',1,2,date(1),0,0])
    check('Reagendamento ignora a propria reserva e matriz diaria exibe IDs',
          'Agendamento atualizado.' in out and '#1' in out and 'Livre' in out)
    out = run(base, [11,4,2,date(1),'10:00',0,0])
    check('Reagendamento com conflito conserva horario anterior',
          'Conflito: animal ja possui' in out and read_db(base)['agenda'][1]['inicio'] == '2')
    out = run(base, [11,5,2,1,1,2,3,date(1),'09:00','Nova reserva',1,0,0])
    check('Cancelamento libera a matriz e conserva o registro cancelado',
          read_db(base)['agenda'][1]['status'] == '2' and len(read_db(base)['agenda']) == 4)

    out = run(base, [5,1,4,1,'Nome temporario','Gato','SRD',3,1,10,4,1,0,0])
    check('Inativacao de animal, transferencia e inativacao de tutor respeitam vinculos',
          'Resolva os agendamentos pendentes' in out and 'Alteracao cancelada.' in out
          and 'Tutor possui animal ativo' in out and read_db(base)['animais'][0]['nome'] == 'Café com Leite')

    out = run(base, [6,1,date(-2),'nan','-5','100,123','100,50','Consulta realizada',1,
                     7,1,date(-1),'90','Aplicacao registrada','V10',date(-2),date(30),1,
                     8,1,9,13,today.year,0])
    db = read_db(base)
    check('Consulta e vacina geram historico, valores em centavos e retorno validado',
          len(db['historico']) == 2 and db['historico'][0]['valor'] == '10050'
          and 'Proxima dose nao pode ser anterior' in out and 'Vacina: V10' in out)
    check('Matriz anual soma somente atendimentos efetivos', 'Valor total registrado: R$ 190,50' in out)
    out = run(base, [7,1,date(-10),0,'Registro antigo','Vacina anterior',0,1,2,0])
    check('Vacina antiga inserida depois nao substitui retorno da aplicacao mais recente',
          'Proximo retorno: ' + date(30) in out)
    out = run(base, [7,2,date(-1),0,'Registro sem retorno','Vacina teste',0,1,9,0])
    check('Retorno sem data aparece no acompanhamento sem declarar vacinacao completa', 'Retorno nao informado' in out)
    out = run(base, [6,1,date(1),11,6,1,0,0])
    check('Atendimento direto e conclusao de agenda nao aceitam o futuro',
          'nao pode ter data futura' in out and 'antes do horario agendado' in out)

    out = run(base, [12,3,1,'150,25',3,2,'Higiene de ouvidos',3,1,'35,50',0,0,
                     11,1,1,1,date(2),'10:00','Novo valor',1,0,0])
    db = read_db(base)
    check('Servico personalizado e alteracao de preco preservam reservas anteriores',
          len(db['servicos']) == 7 and db['agenda'][0]['preco'] == '12000'
          and db['agenda'][-1]['preco'] == '15025' and db['agenda'][-1]['blocos'] == '3')
    out = run(base, [12,4,7,1,0,11,1,1,7,0,0])
    check('Servico inativo nao pode receber novos agendamentos', 'Servico nao selecionado ou inativo.' in out)
    out = run(base, [10,1,'Cadastro interrompido'])
    check('Fim de entrada descarta formulario incompleto sem corromper base',
          len(read_db(base)['tutores']) == 2 and 'Formulario incompleto descartado' in out)
    out = run(base, [10,3,2,'Maria Atualizada','75912345678','maria@example.com',0,0])
    check('Alteracao de tutor e persistencia apos reiniciar', read_db(base)['tutores'][1]['nome'] == 'Maria Atualizada')

    demo = root / 'demo'; demo.mkdir()
    out = run(demo, [11,6,3,'Consulta de demonstracao concluida',1,6,3,0,8,2,13,today.year,0], demo=True)
    db = read_db(demo, True)
    check('Demonstracao conclui atendimento e impede dupla conclusao',
          db['agenda'][2]['status'] == '1' and len(db['historico']) == 3
          and 'Apenas agendamentos pendentes' in out and 'Origem: agendamento #3' in out)
    out = run(demo, [6,2,date(-1),0], demo=True)
    check('Registro direto nao duplica servico ja vinculado a agenda na data',
          'Ja existe agendamento deste servico' in out and len(read_db(demo, True)['historico']) == 3)
    out = run(demo, [5,2,1,1,1,'Novo animal','Gato','SRD',1,8,2,0], demo=True)
    check('Exclusao logica conserva historico e novos animais recebem IDs novos',
          read_db(demo, True)['animais'][1]['ativo'] == '0'
          and read_db(demo, True)['animais'][3]['id'] == '4' and 'Consulta de demonstracao concluida' in out)
    run(demo, [0])
    check('Base de demonstracao e base principal sao independentes',
          len(read_db(demo)['animais']) == 0 and len(read_db(demo, True)['animais']) == 4)

    savefile = demo / 'dados_demo.txt'
    valid = savefile.read_bytes()
    damaged = valid[:len(valid)//2]
    savefile.write_bytes(damaged)
    out = run(demo, [0], demo=True, status=1)
    check('Arquivo incompleto e recusado sem sobrescrever dados originais',
          'Falha ao carregar' in out and savefile.read_bytes() == damaged)
    savefile.write_bytes(valid)
    run(demo, [0], demo=True)
    check('Base valida volta a abrir apos restauracao', savefile.read_bytes() == valid)

    # Simula falha de escrita criando uma pasta no caminho do arquivo temporario.
    blocked = root / 'falha_gravacao'; blocked.mkdir()
    run(blocked, [0])
    before = (blocked / 'dados_petcontrol.txt').read_bytes()
    (blocked / 'dados_petcontrol.txt.tmp').mkdir()
    out = run(blocked, [10,1,'Tutor em memoria','75912345678','',0,0], status=1)
    check('Falha ao salvar e visivel e nao destroi o arquivo anterior',
          'nao foi possivel salvar' in out and 'sistema continua aberto' in out
          and (blocked / 'dados_petcontrol.txt').read_bytes() == before)

    capacity = root / 'limite'; capacity.mkdir()
    commands = [10]
    for i in range(100):
        commands += [1, f'Tutor {i + 1}', '75912345678', '']
    commands += [1,0]
    for i in range(100):
        commands += [1,1,f'Animal {i + 1}','Gato','SRD',1]
    commands += [1,0]
    out = run(capacity, commands)
    check('Capacidade de 100 tutores e 100 animais e respeitada sem ultrapassar vetores',
          len(read_db(capacity)['tutores']) == 100 and len(read_db(capacity)['animais']) == 100
          and 'Limite de tutores atingido.' in out and 'Limite de animais atingido.' in out)

    calendar = root / 'calendario'; calendar.mkdir()
    out = run(calendar, [11,2,'29/02/2027','29/02/2028',0,0], demo=True)
    check('Calendario diferencia fevereiro comum de ano bissexto',
          out.count('Data invalida.') == 1 and 'AGENDA DE 29/02/2028' in out)

print(f'\n{len(checks)} verificacoes aprovadas.')
if args.relatorio:
    pathlib.Path(args.relatorio).write_text(json.dumps({'quantidade':len(checks), 'verificacoes':checks},
                                                     ensure_ascii=False, indent=2), encoding='utf-8')
