// Modulo logico PetControl: compilado pela unidade PetControl.cpp.
// ---------------- Atendimento, consulta, vacina e historico ----------------
void dadosClinicos(Atendimento& a) {
    const string& nome = sistema.servicos[a.servicoId - 1].nome;
    string orientacao = "Descricao do atendimento / observacoes";
    if (nome.find("Exame") != string::npos) orientacao = "Exame: informe tipo, resultado/laudo e observacoes";
    else if (nome.find("Medicamento") != string::npos) orientacao = "Medicamento: nome, dose, frequencia, periodo e orientacoes";
    else if (nome.find("Hotel") != string::npos || nome.find("DayCare") != string::npos)
        orientacao = "Hospedagem/creche: dias, entrada, retirada, alimentacao e cuidados";
    else if (nome.find("Taxi-Dog") != string::npos) orientacao = "Taxi-Dog: origem, destino, horario e observacoes";
    else if (nome.find("Adestramento") != string::npos) orientacao = "Adestramento: objetivo, comportamento observado e plano";
    else if (nome.find("Clube") != string::npos || nome.find("Beneficios") != string::npos)
        orientacao = "Plano: plano contratado, inicio, validade e beneficios acordados";
    else if (nome.find("CRM") != string::npos) orientacao = "CRM: contato, retorno combinado e preferencias do cliente";
    a.descricao = lerTexto(orientacao + ": ", 500);
    if (sistema.servicos[a.servicoId - 1].vacina) {
        a.vacinaAplicada = lerTexto("Nome da vacina aplicada: ");
        do {
            a.proximaDose = lerData("Proxima dose informada pelo veterinario (DD/MM/AAAA ou 0): ", true);
            if (dataVazia(a.proximaDose) || chave(a.proximaDose) >= chave(a.data)) break;
            cout << "Proxima dose nao pode ser anterior a aplicacao.\n";
        } while (true);
    }
}
void registrarDireto(int servicoId) {
    if (sistema.nh == MAX_ATENDIMENTOS) { cout << "Limite de historico atingido.\n"; return; }
    const Servico& s = sistema.servicos[servicoId - 1];
    if (!s.ativo) { cout << "Ative este servico no catalogo antes de registrar.\n"; return; }
    titulo("REGISTRAR " + s.nome + " JA REALIZADA (SEM AGENDAMENTO)");
    cout << "Se existe agendamento, conclua-o no menu 11 para evitar duplicidade.\n";
    int i = escolherAnimal(); if (i < 0) return;
    Atendimento a = Atendimento();
    a.id = sistema.nh + 1; a.animalId = sistema.animais[i].id; a.tutorId = sistema.animais[i].tutorId; a.servicoId = servicoId;
    a.data = lerData("Data do atendimento (DD/MM/AAAA): ");
    if (chave(a.data) > chave(hoje())) { cout << "Atendimento realizado nao pode ter data futura.\n"; return; }
    for (int j = 0; j < sistema.ng; ++j) {
        const Agendamento& g = sistema.agendamentos[j];
        if (g.status != CANCELADO && g.animalId == a.animalId && g.servicoId == servicoId && chave(g.data) == chave(a.data)) {
            cout << "Ja existe agendamento deste servico nesta data. Consulte ou conclua o #" << g.id << " no menu 11.\n"; return;
        }
    }
    a.valorCentavos = lerDinheiro("Valor do atendimento em reais (0 se gratuito): ");
    dadosClinicos(a); if (!confirmar("Confirmar registro?")) return;
    sistema.atendimentos[sistema.nh++] = a;
    cout << "Atendimento registrado com ID " << a.id << ".\n"; gravarAlteracao();
}
void registrarConsulta() { registrarDireto(1); }
void registrarVacina() { registrarDireto(2); }
void concluirAgendamento() {
    if (sistema.nh == MAX_ATENDIMENTOS) { cout << "Limite de historico atingido.\n"; return; }
    int i = escolherAgendamento(); if (i < 0) return;
    Agendamento& g = sistema.agendamentos[i];
    if (chave(g.data) > chave(hoje()) || (chave(g.data) == chave(hoje()) && !inicioNoPassado(g.data, g.inicio))) {
        cout << "Nao e permitido concluir atendimento antes do horario agendado.\n"; return;
    }
    mostrarAgendamento(g);
    Atendimento a = Atendimento();
    a.id = sistema.nh + 1; a.animalId = g.animalId; a.tutorId = g.tutorId; a.servicoId = g.servicoId;
    a.agendamentoId = g.id; a.data = g.data; a.valorCentavos = g.precoCentavos;
    dadosClinicos(a); if (!confirmar("Confirmar conclusao e incluir no historico?")) return;
    sistema.atendimentos[sistema.nh++] = a; g.status = CONCLUIDO;
    cout << "Atendimento concluido e incluido no historico.\n"; gravarAlteracao();
}
void consultarHistorico() {
    titulo("HISTORICO DO ANIMAL");
    int i = escolherAnimal(true); if (i < 0) return;
    mostrarAnimal(sistema.animais[i]); int n = 0; long long gastoRegistrado = 0;
    for (int j = 0; j < sistema.nh; ++j) {
        const Atendimento& a = sistema.atendimentos[j]; if (a.animalId != sistema.animais[i].id) continue;
        cout << "\nRegistro #" << a.id << " | " << formatarData(a.data) << " | " << nomeServico(a.servicoId)
             << " | " << dinheiro(a.valorCentavos) << "\nTutor no atendimento: " << nomeTutor(a.tutorId)
             << "\nDescricao: " << a.descricao << '\n';
        if (!a.vacinaAplicada.empty()) cout << "Vacina: " << a.vacinaAplicada << " | Proxima dose: " << formatarData(a.proximaDose) << '\n';
        if (a.agendamentoId) cout << "Origem: agendamento #" << a.agendamentoId << '\n';
        gastoRegistrado += a.valorCentavos;
        ++n;
    }
    if (!n) cout << "Nenhum atendimento realizado para este animal.\n";
    cout << "\nResumo financeiro: " << n << " servico(s) realizado(s), valor registrado "
         << dinheiro(gastoRegistrado) << ".\n";
    cout << "\nAgendamentos deste animal:\n"; n = 0;
    for (int j = 0; j < sistema.ng; ++j)
        if (sistema.agendamentos[j].animalId == sistema.animais[i].id) { mostrarAgendamento(sistema.agendamentos[j]); ++n; }
    if (!n) cout << "Nenhum agendamento.\n";
}
void menuAgenda() {
    int op;
    do {
        titulo("AGENDAMENTO DE CONSULTAS E SERVICOS");
        cout << "1. Novo agendamento\n2. Agenda diaria (matriz de horarios)\n3. Listar todos\n"
             << "4. Reagendar\n5. Cancelar\n6. Concluir atendimento\n0. Voltar\n";
        op = lerInteiro("Opcao: ", 0, 6);
        switch (op) {
            case 1: agendar(); break; case 2: exibirAgenda(); break; case 3: listarAgendamentos(); break;
            case 4: reagendar(); break; case 5: cancelarAgendamento(); break; case 6: concluirAgendamento(); break;
        }
    } while (op != 0);
}
