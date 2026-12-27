// Modulo logico PetControl: compilado pela unidade PetControl.cpp.
// ---------------- Tutores e animais ----------------
void listarTutores(bool todos = false) {
    titulo(todos ? "TUTORES (INCLUINDO INATIVOS)" : "TUTORES ATIVOS");
    int n = 0;
    for (int i = 0; i < sistema.nt; ++i) {
        const Tutor& t = sistema.tutores[i];
        if (!todos && !t.ativo) continue;
        cout << "#" << t.id << " | " << t.nome << " | " << t.telefone
             << " | " << (t.email.empty() ? "Sem e-mail" : t.email) << (t.ativo ? "" : " [INATIVO]") << '\n';
        ++n;
    }
    if (!n) cout << "Nenhum tutor encontrado.\n";
}
int escolherTutor() {
    listarTutores();
    int i = indiceTutor(lerInteiro("ID do tutor (0 cancela): ", 0, MAX_TUTORES));
    if (i < 0 || !sistema.tutores[i].ativo) { cout << "Tutor nao selecionado ou inativo.\n"; return -1; }
    return i;
}
void cadastrarTutor() {
    if (sistema.nt == MAX_TUTORES) { cout << "Limite de tutores atingido.\n"; return; }
    titulo("CADASTRAR CLIENTE / TUTOR");
    Tutor t = Tutor();
    t.id = sistema.nt + 1; t.ativo = true;
    t.nome = lerTexto("Nome completo: "); t.telefone = lerTelefone(); t.email = lerEmail();
    sistema.tutores[sistema.nt++] = t;
    cout << "Tutor cadastrado com ID " << t.id << ".\n";
    gravarAlteracao();
}
void alterarTutor() {
    int i = escolherTutor(); if (i < 0) return;
    Tutor t = sistema.tutores[i];
    t.nome = lerTexto("Nome completo: "); t.telefone = lerTelefone(); t.email = lerEmail();
    sistema.tutores[i] = t;
    cout << "Tutor atualizado.\n"; gravarAlteracao();
}
void excluirTutor() {
    int i = escolherTutor(); if (i < 0) return;
    for (int j = 0; j < sistema.na; ++j)
        if (sistema.animais[j].ativo && sistema.animais[j].tutorId == sistema.tutores[i].id) {
            cout << "Tutor possui animal ativo. Transfira ou inative o animal primeiro.\n"; return;
        }
    for (int j = 0; j < sistema.ng; ++j)
        if (sistema.agendamentos[j].status == AGENDADO && sistema.agendamentos[j].tutorId == sistema.tutores[i].id) {
            cout << "Tutor possui agendamento pendente. Resolva o agendamento primeiro.\n"; return;
        }
    if (!confirmar("Inativar tutor preservando o historico?")) return;
    sistema.tutores[i].ativo = false; cout << "Tutor inativado.\n"; gravarAlteracao();
}
void menuTutores() {
    int op;
    do {
        titulo("CLIENTES / TUTORES");
        cout << "1. Cadastrar\n2. Listar ativos\n3. Alterar\n4. Inativar\n5. Listar todos\n0. Voltar\n";
        op = lerInteiro("Opcao: ", 0, 5);
        switch (op) {
            case 1: cadastrarTutor(); break; case 2: listarTutores(); break;
            case 3: alterarTutor(); break; case 4: excluirTutor(); break; case 5: listarTutores(true); break;
        }
    } while (op != 0);
}
int ultimaVacina(int animalId) {
    int pos = -1;
    for (int i = 0; i < sistema.nh; ++i) {
        const Atendimento& a = sistema.atendimentos[i];
        if (a.animalId == animalId && !a.vacinaAplicada.empty()
            && (pos == -1 || chave(a.data) >= chave(sistema.atendimentos[pos].data))) pos = i;
    }
    return pos;
}
string situacaoVacina(int animalId) {
    int i = ultimaVacina(animalId);
    if (i < 0) return "Sem registro vacinal";
    Data d = sistema.atendimentos[i].proximaDose;
    if (dataVazia(d)) return "Retorno nao informado";
    return string(chave(d) <= chave(hoje()) ? "Retorno pendente: " : "Proximo retorno: ") + formatarData(d);
}
void mostrarAnimal(const Animal& a) {
    cout << "#" << a.id << " | " << a.nome << " | " << a.especie << " | " << a.raca
         << " | " << a.idade << " ano(s)" << (a.ativo ? "" : " [INATIVO]") << '\n'
         << "   Tutor #" << a.tutorId << ": " << nomeTutor(a.tutorId) << " | " << situacaoVacina(a.id) << '\n';
}
void listarAnimais(bool todos = false) {
    titulo(todos ? "ANIMAIS (INCLUINDO INATIVOS)" : "ANIMAIS ATIVOS");
    int n = 0;
    for (int i = 0; i < sistema.na; ++i) if (todos || sistema.animais[i].ativo) { mostrarAnimal(sistema.animais[i]); ++n; }
    if (!n) cout << "Nenhum animal cadastrado.\n";
}
int escolherAnimal(bool inativos = false) {
    int id = lerInteiro("ID do animal (0 cancela): ", 0, MAX_ANIMAIS);
    int i = indiceAnimal(id);
    if (i < 0 || (!inativos && !sistema.animais[i].ativo)) { cout << "Animal nao encontrado ou inativo.\n"; return -1; }
    return i;
}
void cadastrarAnimal() {
    if (sistema.na == MAX_ANIMAIS) { cout << "Limite de animais atingido.\n"; return; }
    titulo("CADASTRAR ANIMAL");
    int t = escolherTutor(); if (t < 0) return;
    Animal a = Animal();
    a.id = sistema.na + 1; a.tutorId = sistema.tutores[t].id; a.ativo = true;
    a.nome = lerTexto("Nome do animal: "); a.especie = lerTexto("Especie: ", 40);
    a.raca = lerTexto("Raca (ou SRD): ", 60); a.idade = lerInteiro("Idade em anos (0 para menos de 1 ano): ", 0, 100);
    sistema.animais[sistema.na++] = a;
    cout << "Animal cadastrado com ID " << a.id << ".\n"; gravarAlteracao();
}
void buscarAnimal() {
    titulo("BUSCAR ANIMAL");
    cout << "1. Por ID (inclui inativos)\n2. Por trecho do nome (inclui inativos)\n0. Voltar\n";
    int op = lerInteiro("Opcao: ", 0, 2);
    if (op == 1) { int i = escolherAnimal(true); if (i >= 0) mostrarAnimal(sistema.animais[i]); }
    if (op == 2) {
        string termo = lerTexto("Trecho do nome (diferencia maiusculas e acentos): ");
        int n = 0;
        for (int i = 0; i < sistema.na; ++i)
            if (sistema.animais[i].nome.find(termo) != string::npos) { mostrarAnimal(sistema.animais[i]); ++n; }
        if (!n) cout << "Animal nao encontrado.\n";
    }
}
bool temAgendamento(int animalId) {
    for (int i = 0; i < sistema.ng; ++i)
        if (sistema.agendamentos[i].animalId == animalId && sistema.agendamentos[i].status == AGENDADO) return true;
    return false;
}
void alterarAnimal() {
    titulo("ALTERAR ANIMAL");
    int i = escolherAnimal(); if (i < 0) return;
    Animal a = sistema.animais[i];
    a.nome = lerTexto("Nome: "); a.especie = lerTexto("Especie: ", 40); a.raca = lerTexto("Raca: ", 60);
    a.idade = lerInteiro("Idade em anos: ", 0, 100);
    if (confirmar("Alterar tutor?")) {
        if (temAgendamento(a.id)) { cout << "Resolva os agendamentos antes de transferir. Alteracao cancelada.\n"; return; }
        int t = escolherTutor(); if (t < 0) return;
        a.tutorId = sistema.tutores[t].id;
    }
    sistema.animais[i] = a; cout << "Animal atualizado.\n"; gravarAlteracao();
}
void excluirAnimal() {
    titulo("INATIVAR ANIMAL");
    int i = escolherAnimal(); if (i < 0) return;
    if (temAgendamento(sistema.animais[i].id)) { cout << "Resolva os agendamentos pendentes antes de inativar.\n"; return; }
    if (!confirmar("Inativar animal preservando historico e ID?")) return;
    sistema.animais[i].ativo = false; cout << "Animal inativado.\n"; gravarAlteracao();
}
void listarVacinasPendentes() {
    titulo("ACOMPANHAMENTO VACINAL");
    cout << "Mostra falta de registro, retorno sem data e retorno vencido ou para hoje.\n";
    int n = 0;
    for (int i = 0; i < sistema.na; ++i) {
        const Animal& a = sistema.animais[i]; if (!a.ativo) continue;
        int v = ultimaVacina(a.id);
        if (v < 0 || dataVazia(sistema.atendimentos[v].proximaDose) || chave(sistema.atendimentos[v].proximaDose) <= chave(hoje())) {
            mostrarAnimal(a); ++n;
        }
    }
    if (!n) cout << "Nenhuma pendencia no controle de retorno informado.\n";
    cout << "Este controle acompanha o ultimo registro; nao representa carteira vacinal completa.\n";
}
